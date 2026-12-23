#pragma once
#include <atomic>
#include <immintrin.h>
#include "../Util/Aligned.h"
#include "../Util/Assert.h"
#include "../Util/Concepts/Empty.h"
#include "../Util/Concepts/FixSized.h"
#include "../Util/Concepts/FreeFunction.h"
#include "../Util/Concepts/LinearContainer.h"
#include "../Util/Concepts/Optional.h"
#include "../Util/Concepts/RegisterSizedCopiableFunctor.h"
#include "../Util/Concepts/Sig.h"
#include "../Util/Concepts/Trivial.h"
#include "../Util/DataStructures/OptionalImpl.h"
#include "../Util/DataStructures/StaticVector.h"
#include "../Util/Identity.h"
#include "../Util/IndexTypeOf.h"
#include "../Util/Inline.h"
#include "../Util/Iota.h"
#include "../Util/Macro/Equal.h"
#include "../Util/Macro/If.h"
#include "../Util/Macro/MovForward.h"
#include "../Util/Macro/NoCopyMove.h"
#include "../Util/Macro/PlacementNew.h"
#include "../Util/Macro/Pragma.h"
#include "../Util/MaxThreadCount.h"
#include "../Util/NextAligned.h"
#include "../Util/SmallBigType.h"
#include "../Util/SpinLock.h"
#include "../Util/StopToken.h"
#include "WinAPI/NTDLL.h"
PRAGMA_GCC(GCC diagnostic push);PRAGMA_GCC(GCC diagnostic ignored "-Winterference-size");
PRAGMA_MSVC(warning(push));PRAGMA_MSVC(warning(disable : 4324));
namespace Windows
{
	INLINE ThreadCount cpu_core_count()noexcept
	{
		ASSERT(thisPeb().numberOfProcessors <= max_thread_count);
		return static_cast<ThreadCount>(thisPeb().numberOfProcessors);
	}
	struct Thread
	{
		NO_COPY_MOVE(Thread)
	private:
		HANDLE m_handle;
		Thread() = delete;
	public:
		INLINE Thread($Sig<void()> auto&& action, ThreadFlag flags = ThreadFlag::skip_thread_attach, usize stack_commit = 0, usize stack_reserve = 0)noexcept
		{
			using Functor = std::remove_cvref_t<decltype(action)>;
			if constexpr ($FreeFunction<Functor>)
				NTDLL::NtCreateThreadEx(
					&m_handle,
					THREAD_ALL_ACCESS,
					nullptr,
					NTDLL::NtCurrentProcess(),
				#if BITNESS == 64
					std::bit_cast<u32(__stdcall*)(void*)>(+action),//returns whatever is in eax when action return
					nullptr,
				#else
					std::bit_cast<u32(__stdcall*)(void*)>(Identity<void(__stdcall*)(usize)>{ [](usize arg) IF_ELSE(EQUAL(BITNESS, 64), static,) {std::bit_cast<decltype(+action)>(arg)(); } }),//returns whatever is in eax when action return
					std::bit_cast<void*>(+action),
				#endif
					flags,
					0,
					stack_commit,
					stack_reserve,
					nullptr
				);
			else if constexpr ($RegisterSizedCopiableFunctor<Functor>)
				NTDLL::NtCreateThreadEx(
					&m_handle,
					THREAD_ALL_ACCESS,
					nullptr,
					NTDLL::NtCurrentProcess(),
					std::bit_cast<u32(__stdcall*)(void*)>(Identity<void(__stdcall*)(usize)>{ [] (usize pParam) IF_ELSE(EQUAL(BITNESS,64),static,) { std::bit_cast<Functor>(static_cast<UnsignedBytes<sizeof(Functor)>>(pParam))(); }}),//returns whatever is in eax when action return
					std::bit_cast<void*>(usize{ std::bit_cast<UnsignedBytes<sizeof(Functor)>>(action) }),
					flags,
					0,
					stack_commit,
					stack_reserve,
					nullptr
				);
			else
			#if 1
				static_assert(0, "requires allocation / deallocation across different threads");
			#else
				NTDLL::NtCreateThreadEx(
					&m_handle,
					THREAD_ALL_ACCESS,
					nullptr,
					NTDLL::NtCurrentProcess(),
					std::bit_cast<u32(__stdcall*)(void*)>(Identity<void(__stdcall*)(Functor*)>{ [] (Functor* pParam) IF_ELSE(EQUAL(BITNESS, 64), static,) { (*pParam)(); delete pParam; }}),//returns whatever is in eax when action return
					new Functor{ FWD(action) },
					flags,
					0,
					stack_commit,
					stack_reserve,
					nullptr
				);
			#endif
		}
		INLINE ~Thread()noexcept { NTDLL::NtClose(m_handle); }
		INLINE HANDLE handle()const noexcept { return m_handle; }
		INLINE void join()const noexcept { NTDLL::NtWaitForSingleObject(m_handle, 0, nullptr);/* Kernel32::WaitForSingleObjectEx(m_handle, INFINITE, 0);*/ }
	};STATIC_ASSERT(sizeof(HANDLE) == sizeof(Thread));

	INLINE void join($LinearContainerOf<Thread> auto&& threads)noexcept
	{
		if constexpr ($FixSized<decltype(threads)>)
		{
			static constexpr auto size{ static_size<std::remove_cvref_t<decltype(threads)>> };
			[] <usize...I>(std::index_sequence<I...>)static consteval
			{
				return[](const HANDLE* pThreads)STATIC_LAMBDA_INLINE
				{
					(..., [pThreads]LAMBDA_INLINE
					{
						static constexpr auto offset{ compact<I * MAXIMUM_WAIT_OBJECTS> };
						static constexpr auto count{ compact<((I + 1) * MAXIMUM_WAIT_OBJECTS <= size) ? MAXIMUM_WAIT_OBJECTS : (size - I * MAXIMUM_WAIT_OBJECTS)> };
						if constexpr (count == 1)
							NTDLL::NtWaitForSingleObject(pThreads[offset], 0, nullptr);
						else
							NTDLL::NtWaitForMultipleObjects
							(
								count,
								pThreads + offset,
								WAIT_TYPE::WaitAll,
								0,
								nullptr
							);
					}());
				};
			}(std::make_index_sequence<next_aligned_greater_equal<MAXIMUM_WAIT_OBJECTS>(usize{ size }) / MAXIMUM_WAIT_OBJECTS>{})(reinterpret_cast<const HANDLE*>(threads.data()));
		}
		else
		{
			using Index = IndexOf<decltype(threads)>;
			const Index totalSize{ threads.size() };
			for (Index index{}; index != totalSize; )
			{
				const auto size{ Algo::min(static_cast<Index>(totalSize - index), compact<MAXIMUM_WAIT_OBJECTS>) };
				NTDLL::NtWaitForMultipleObjects(size, reinterpret_cast<const HANDLE*>(threads.data()) + index, WAIT_TYPE::WaitAll, 0, nullptr);
				index += size;
			}
		}
	}
}

INLINE void parallel_invoke($Sig<void()> auto&& action0, $Sig<void()> auto&& ...actions)noexcept
{
	if constexpr (sizeof...(actions) == 0)
		action0();
	else
	{
		if constexpr ((...&&$RegisterSizedCopiableFunctor<decltype(actions)>))
		{
			std::array<Windows::Thread, sizeof...(actions)> threads{ FWD(actions)... };
			action0();
			join(threads);
		}
		else if constexpr ((...&&!$RegisterSizedCopiableFunctor<decltype(actions)>))
		{
			std::array<Windows::Thread, sizeof...(actions)> threads{ [pAction = &actions] LAMBDA_INLINE{ (*pAction)(); }... };
			action0();
			join(threads);
		}
		else
		{
			std::array<Windows::Thread, sizeof...(actions)> threads{ [&]LAMBDA_INLINE -> Windows::Thread
			{
				if constexpr ($RegisterSizedCopiableFunctor<decltype(actions)>)return { FWD(actions) };
				else                                                           return { [pAction = &actions] LAMBDA_INLINE{ (*pAction)(); } };
			}()... };
			action0();
			join(threads);
		}
	}
}

namespace Parallel
{
	template<class Container>struct IndexImpl;
	template<class Container>requires(requires(Container container){ *(container.begin() + container.size()); } && !$FixSized<Container>)struct IndexImpl<Container> { using type = IndexOf<Container>;              };
	template<class Container>requires(requires(Container container){ *(container.begin() + container.size()); } &&  $FixSized<Container>)struct IndexImpl<Container> { using type = Compact<static_size<Container>>; };
	template<class Container>using  Index = typename IndexImpl<std::remove_cvref_t<Container>>::type;
	template<class Container>using  Tid   = Smallest<Index<Container>, ThreadCount>;
	template<class Container>using  Iter  = std::remove_cvref_t<decltype(std::declval<Container&>().begin())>;
	template<class Container>
	constexpr auto max_range_size{ []static
	{
		if constexpr ($FixSized<Container>)return compact<static_size<Container>>;
		else                               return compact<Index<Container>(-1)>;
	}() };
	template<class Container>
	constexpr auto max_worker_count{ compact<Algo::min(max_thread_count, max_range_size<Container>)> };
}
namespace Parallel::For
{
	template<class Container, class Action, bool action, bool tid, bool index, bool stop>struct Work;
	template<class Container, class Action>struct Work<Container, Action, 0, 0, 0, 0>{ std::atomic<u64>* pINext; Iter<Container> pFirst;                                                                                                   };
	template<class Container, class Action>struct Work<Container, Action, 0, 0, 0, 1>{ std::atomic<u64>* pINext; Iter<Container> pFirst;                                                                   const std::atomic<bool>* pStop; };
	template<class Container, class Action>struct Work<Container, Action, 0, 0, 1, 0>{ std::atomic<u64>* pINext; Iter<Container> pFirst; Index<Container> range_size;                                                                      };
	template<class Container, class Action>struct Work<Container, Action, 0, 0, 1, 1>{ std::atomic<u64>* pINext; Iter<Container> pFirst; Index<Container> range_size;                                      const std::atomic<bool>* pStop; };
	template<class Container, class Action>struct Work<Container, Action, 0, 1, 0, 0>{ std::atomic<u64>* pINext; Iter<Container> pFirst;                                               Tid<Container> tid;                                 };
	template<class Container, class Action>struct Work<Container, Action, 0, 1, 0, 1>{ std::atomic<u64>* pINext; Iter<Container> pFirst;                                               Tid<Container> tid; const std::atomic<bool>* pStop; };
	template<class Container, class Action>struct Work<Container, Action, 0, 1, 1, 0>{ std::atomic<u64>* pINext; Iter<Container> pFirst; Index<Container> range_size;                  Tid<Container> tid;                                 };
	template<class Container, class Action>struct Work<Container, Action, 0, 1, 1, 1>{ std::atomic<u64>* pINext; Iter<Container> pFirst; Index<Container> range_size;                  Tid<Container> tid; const std::atomic<bool>* pStop; };
	template<class Container, class Action>struct Work<Container, Action, 1, 0, 0, 0>{ std::atomic<u64>* pINext; Iter<Container> pFirst;                              Action* pAction;                                                     };
	template<class Container, class Action>struct Work<Container, Action, 1, 0, 0, 1>{ std::atomic<u64>* pINext; Iter<Container> pFirst;                              Action* pAction;                     const std::atomic<bool>* pStop; };
	template<class Container, class Action>struct Work<Container, Action, 1, 0, 1, 0>{ std::atomic<u64>* pINext; Iter<Container> pFirst; Index<Container> range_size; Action* pAction;                                                     };
	template<class Container, class Action>struct Work<Container, Action, 1, 0, 1, 1>{ std::atomic<u64>* pINext; Iter<Container> pFirst; Index<Container> range_size; Action* pAction;                     const std::atomic<bool>* pStop; };
	template<class Container, class Action>struct Work<Container, Action, 1, 1, 0, 0>{ std::atomic<u64>* pINext; Iter<Container> pFirst;                              Action* pAction; Tid<Container> tid;                                 };
	template<class Container, class Action>struct Work<Container, Action, 1, 1, 0, 1>{ std::atomic<u64>* pINext; Iter<Container> pFirst;                              Action* pAction; Tid<Container> tid; const std::atomic<bool>* pStop; };
	template<class Container, class Action>struct Work<Container, Action, 1, 1, 1, 0>{ std::atomic<u64>* pINext; Iter<Container> pFirst; Index<Container> range_size; Action* pAction; Tid<Container> tid;                                 };
	template<class Container, class Action>struct Work<Container, Action, 1, 1, 1, 1>{ std::atomic<u64>* pINext; Iter<Container> pFirst; Index<Container> range_size; Action* pAction; Tid<Container> tid; const std::atomic<bool>* pStop; };
}
namespace Parallel::Reduce
{
	template<class Container, class Init, class Action, class Finalize, bool init, bool action, bool finalize, bool index>struct Work;
	template<class Container, class Init, class Action, class Finalize>struct Work<Container, Init, Action, Finalize, 0, 0, 0, 0>{ std::atomic<u64>* pINext; Iter<Container> pFirst; SpinLock* pLock;                                                                                 };
	template<class Container, class Init, class Action, class Finalize>struct Work<Container, Init, Action, Finalize, 0, 0, 0, 1>{ std::atomic<u64>* pINext; Iter<Container> pFirst; SpinLock* pLock;                                                    Index<Container> range_size; };
	template<class Container, class Init, class Action, class Finalize>struct Work<Container, Init, Action, Finalize, 0, 0, 1, 0>{ std::atomic<u64>* pINext; Iter<Container> pFirst; SpinLock* pLock;                               Finalize* pFinalize;                              };
	template<class Container, class Init, class Action, class Finalize>struct Work<Container, Init, Action, Finalize, 0, 0, 1, 1>{ std::atomic<u64>* pINext; Iter<Container> pFirst; SpinLock* pLock;                               Finalize* pFinalize; Index<Container> range_size; };
	template<class Container, class Init, class Action, class Finalize>struct Work<Container, Init, Action, Finalize, 0, 1, 0, 0>{ std::atomic<u64>* pINext; Iter<Container> pFirst; SpinLock* pLock;              Action* pAction;                                                   };
	template<class Container, class Init, class Action, class Finalize>struct Work<Container, Init, Action, Finalize, 0, 1, 0, 1>{ std::atomic<u64>* pINext; Iter<Container> pFirst; SpinLock* pLock;              Action* pAction;                      Index<Container> range_size; };
	template<class Container, class Init, class Action, class Finalize>struct Work<Container, Init, Action, Finalize, 0, 1, 1, 0>{ std::atomic<u64>* pINext; Iter<Container> pFirst; SpinLock* pLock;              Action* pAction; Finalize* pFinalize;                              };
	template<class Container, class Init, class Action, class Finalize>struct Work<Container, Init, Action, Finalize, 0, 1, 1, 1>{ std::atomic<u64>* pINext; Iter<Container> pFirst; SpinLock* pLock;              Action* pAction; Finalize* pFinalize; Index<Container> range_size; };
	template<class Container, class Init, class Action, class Finalize>struct Work<Container, Init, Action, Finalize, 1, 0, 0, 0>{ std::atomic<u64>* pINext; Iter<Container> pFirst; SpinLock* pLock; Init* pInit;                                                                    };
	template<class Container, class Init, class Action, class Finalize>struct Work<Container, Init, Action, Finalize, 1, 0, 0, 1>{ std::atomic<u64>* pINext; Iter<Container> pFirst; SpinLock* pLock; Init* pInit;                                       Index<Container> range_size; };
	template<class Container, class Init, class Action, class Finalize>struct Work<Container, Init, Action, Finalize, 1, 0, 1, 0>{ std::atomic<u64>* pINext; Iter<Container> pFirst; SpinLock* pLock; Init* pInit;                  Finalize* pFinalize;                              };
	template<class Container, class Init, class Action, class Finalize>struct Work<Container, Init, Action, Finalize, 1, 0, 1, 1>{ std::atomic<u64>* pINext; Iter<Container> pFirst; SpinLock* pLock; Init* pInit;                  Finalize* pFinalize; Index<Container> range_size; };
	template<class Container, class Init, class Action, class Finalize>struct Work<Container, Init, Action, Finalize, 1, 1, 0, 0>{ std::atomic<u64>* pINext; Iter<Container> pFirst; SpinLock* pLock; Init* pInit; Action* pAction;                                                   };
	template<class Container, class Init, class Action, class Finalize>struct Work<Container, Init, Action, Finalize, 1, 1, 0, 1>{ std::atomic<u64>* pINext; Iter<Container> pFirst; SpinLock* pLock; Init* pInit; Action* pAction;                      Index<Container> range_size; };
	template<class Container, class Init, class Action, class Finalize>struct Work<Container, Init, Action, Finalize, 1, 1, 1, 0>{ std::atomic<u64>* pINext; Iter<Container> pFirst; SpinLock* pLock; Init* pInit; Action* pAction; Finalize* pFinalize;                              };
	template<class Container, class Init, class Action, class Finalize>struct Work<Container, Init, Action, Finalize, 1, 1, 1, 1>{ std::atomic<u64>* pINext; Iter<Container> pFirst; SpinLock* pLock; Init* pInit; Action* pAction; Finalize* pFinalize; Index<Container> range_size; };
}
namespace Parallel::FindMap
{
	template<class Container, class Action>struct OptionalImpl;
	template<class Container, class Action>requires requires(Container container, Action action                ){ { action(*container.begin()      ) } -> $Optional; }struct OptionalImpl<Container, Action>{ using type = std::remove_cvref_t<decltype(std::declval<Action>()(*std::declval<Container>().begin()                           ))>; };
	template<class Container, class Action>requires requires(Container container, Action action, StopToken stop){ { action(*container.begin(), stop) } -> $Optional; }struct OptionalImpl<Container, Action>{ using type = std::remove_cvref_t<decltype(std::declval<Action>()(*std::declval<Container>().begin(), std::declval<StopToken>()))>; };
	template<class Container, class Action>using Optional = OptionalImpl<Container, Action>::type;
	template<class Container, class Action, bool action, bool index>struct Work;
	template<class Container, class Action>struct Work<Container, Action, 0, 0>{ std::atomic<u64>* pINext; Optional<Container, Action>* pResult; Iter<Container> pFirst; StopSource* pStop;                                               };
	template<class Container, class Action>struct Work<Container, Action, 0, 1>{ std::atomic<u64>* pINext; Optional<Container, Action>* pResult; Iter<Container> pFirst; StopSource* pStop;                  Index<Container> range_size; };
	template<class Container, class Action>struct Work<Container, Action, 1, 0>{ std::atomic<u64>* pINext; Optional<Container, Action>* pResult; Iter<Container> pFirst; StopSource* pStop; Action* pAction;                              };
	template<class Container, class Action>struct Work<Container, Action, 1, 1>{ std::atomic<u64>* pINext; Optional<Container, Action>* pResult; Iter<Container> pFirst; StopSource* pStop; Action* pAction; Index<Container> range_size; };
}
namespace Parallel::Work
{
	template<class Task>
	struct Shared
	{
		SpinLock lock;
		union { Task tasks[max_thread_count]; };
		ThreadCount worker_count;
		Aligned<std::atomic<ThreadCount>, std::hardware_destructive_interference_size> stack_size{};
		Aligned<std::atomic<ThreadCount>, std::hardware_destructive_interference_size> idle_workers;
		INLINE explicit Shared(ThreadCount worker_count)noexcept: worker_count{ worker_count }, idle_workers{ static_cast<ThreadCount>(worker_count - 1) }{}
		INLINE ~Shared()noexcept requires( $TrivialDtor<Task>) = default;
		INLINE ~Shared()noexcept requires(!$TrivialDtor<Task>)
		{
			for (const auto i : iota_up(stack_size->load(std::memory_order_relaxed)))
				DTOR(tasks[i]);
		}
		[[nodiscard]] INLINE Opt<Task> first_task()noexcept
		{
			for (;;)
			{
				/* */if (idle_workers->load(std::memory_order_acquire) == worker_count)[[unlikely]]return {};//finished
				else if (stack_size  ->load(std::memory_order_relaxed) && lock.try_lock())                   //work found
				{
					if (const ThreadCount size{ stack_size->load(std::memory_order_relaxed) })[[likely]]     //work found
					{
						const ThreadCount size_next{ static_cast<ThreadCount>(size - 1) };
						Opt<Task> result{ MOV(tasks[size_next]) };
						DTOR(tasks[size_next]);
						stack_size->store(size_next, std::memory_order_relaxed);
						idle_workers->store(static_cast<ThreadCount>(idle_workers->load(std::memory_order_relaxed) - 1), std::memory_order_relaxed);
						lock.unlock();
						return result;
					}
					else lock.unlock();
				}
				_mm_pause();
			}
		}
		[[nodiscard]] INLINE Opt<Task> next_task()noexcept
		{
			lock.lock();
			if (const ThreadCount size{ stack_size->load(std::memory_order_relaxed) })[[likely]]//work found
			{
				const ThreadCount size_next{ static_cast<ThreadCount>(size - 1) };
				Opt<Task> result{ MOV(tasks[size_next]) };
				DTOR(tasks[size_next]);
				stack_size->store(size_next, std::memory_order_relaxed);
				lock.unlock();
				return result;
			}
			else if (const ThreadCount next_idle{ static_cast<ThreadCount>(idle_workers->load(std::memory_order_relaxed) + 1) }; next_idle == worker_count)[[unlikely]]//finished
			{
				idle_workers->store(next_idle, std::memory_order_release);
				lock.unlock();
				return {};
			}
			else[[likely]]
			{
				idle_workers->store(next_idle, std::memory_order_relaxed);
				lock.unlock();
				return first_task();
			}
		}
	};
	template<class Task>
	struct Context
	{
	private:
		Shared<Task>* m_pShared;
	public:
		INLINE explicit Context(Shared<Task>& shared)noexcept : m_pShared{ &shared } {}

		[[nodiscard]] INLINE bool has_idle()const noexcept
		{
			return m_pShared->stack_size  ->load(std::memory_order_relaxed)
				<  m_pShared->idle_workers->load(std::memory_order_relaxed);
		}

		[[nodiscard]] INLINE bool try_emplace(auto&&... args)noexcept
		{
			if (!has_idle())[[likely]]return false;
			else
			{
				m_pShared->lock.lock();
				const ThreadCount idle{ m_pShared->idle_workers->load(std::memory_order_relaxed) };
				const ThreadCount size{ m_pShared->stack_size  ->load(std::memory_order_relaxed) };
				const bool push{ size < idle };//only push tasks if there are more idle workers than untaken tasks
				if (push)[[likely]]
				{
					CTOR(m_pShared->tasks[size]){ FWD(args)... };
					m_pShared->stack_size->store(static_cast<ThreadCount>(size + 1), std::memory_order_release);
				}
				m_pShared->lock.unlock();
				return push;
			}
		}
	};
	struct SingleContext
	{
		static consteval bool has_idle()noexcept{ return false; }
		static consteval bool try_emplace(auto&&...)noexcept{ return false; }
	};
	template<class Task, class Action, bool action> struct Work;
	template<class Task, class Action> struct Work<Task, Action, 0> { Shared<Task>* pShared;                  };
	template<class Task, class Action> struct Work<Task, Action, 1> { Shared<Task>* pShared; Action* pAction; };
}

INLINE void parallel_for_impl(auto&& container, auto&& action, ThreadCount worker_limit, $Same<std::atomic<bool>> auto const&...stop)noexcept
requires
(
	sizeof...(stop) <= 1 &&
	(
		requires{ action(*(container.begin() + container.size())); } !=
		requires{ action(*(container.begin() + container.size()), Parallel::Tid<decltype(container)>{}); }
	)
)
{
	ASSERT(worker_limit <= max_thread_count);
	using Container  = std::remove_reference_t<decltype(container)>;//can be const/volatile
	using Action     = std::remove_reference_t<decltype(action)>;   //can be const/volatile
	using Index      = Parallel::Index<Container>;
	using Tid        = Parallel::Tid  <Container>;
	static constexpr bool has_stop{ sizeof...(stop) != 0 };
	static constexpr bool requires_tid{ requires{ action(*(container.begin() + container.size()), Tid{}); } };
	using Work = Parallel::For::Work<Container, Action, !$Empty<Action>, requires_tid, !$FixSized<Container>, has_stop>;
	if constexpr ($FixSized<Container>)
	{
		static constexpr Index range_size{ static_size<Container> };
		if constexpr (range_size != 0)ASSERT(worker_limit);
		if constexpr (range_size == 1)
		{
			if constexpr (has_stop)if ((stop.load(std::memory_order_relaxed) || ...))return;
			if constexpr (requires_tid)action(*container.begin(), Tid{});
			else                       action(*container.begin());
		}
		else if constexpr (range_size > 1)
		{
			Aligned<std::atomic<u64>, std::hardware_destructive_interference_size> iNext{};//because it could reach (worker_limit + range_size), and overflow u32
			const auto worker_count{ Algo::min(worker_limit, range_size) };
			StaticVector<Windows::Thread, Parallel::max_worker_count<Container>> threads{ uninitialized, worker_count };
			if constexpr (requires_tid)
			{
				StaticVector<Work, Parallel::max_worker_count<Container>> works{ uninitialized, worker_count };
				for (const auto tid : iota_up(worker_count))
				{
					if constexpr ($Empty<Action>)CTOR(works[tid]){&*iNext, container.begin(),          tid, &stop...};
					else                         CTOR(works[tid]){&*iNext, container.begin(), &action, tid, &stop...};
					CTOR(threads[tid])
					{
						[work = &works[tid]] LAMBDA_INLINE
						{
							for (;;)
							{
								if constexpr (has_stop)if (work->pStop->load(std::memory_order_relaxed)) [[unlikely]] break;
								const auto idx{ work->pINext->fetch_add(1, std::memory_order_relaxed) };
								if (idx >= range_size) [[unlikely]] break;
								if constexpr ( $Empty<Action>)Action{}        (*(work->pFirst + static_cast<Index>(idx)), work->tid);
								else                          (*work->pAction)(*(work->pFirst + static_cast<Index>(idx)), work->tid);
							}
						}
					};
				}
				join(threads);
			}
			else
			{
				Work work{[&]LAMBDA_INLINE -> Work
				{
					if constexpr ($Empty<Action>)return { &*iNext, container.begin(),          &stop... };
					else                         return { &*iNext, container.begin(), &action, &stop... };
				}()};
				for (Windows::Thread& thread : threads)
				{
					CTOR(thread)
					{
						[&work] LAMBDA_INLINE
						{
							for (;;)
							{
								if constexpr (has_stop)if (work.pStop->load(std::memory_order_relaxed)) [[unlikely]] break;
								const auto idx{ work.pINext->fetch_add(1, std::memory_order_relaxed) };
								if (idx >= range_size) [[unlikely]] break;
								if constexpr ($Empty<Action>)Action{}       (*(work.pFirst + static_cast<Index>(idx)));
								else                         (*work.pAction)(*(work.pFirst + static_cast<Index>(idx)));
							}
						}
					};
				}
				join(threads);
			}
		}
	}
	else
	{
		const Index range_size{ container.size() };
		if (!range_size) [[unlikely]] return;
		ASSERT(worker_limit);
		Aligned<std::atomic<u64>, std::hardware_destructive_interference_size> iNext{};//because it could reach (worker_limit + range_size), and overflow u32
		const auto worker_count{ Algo::min(worker_limit, range_size) };
		StaticVector<Windows::Thread, Parallel::max_worker_count<Container>> threads{ uninitialized, worker_count };
		if constexpr (requires_tid)
		{
			StaticVector<Work, Parallel::max_worker_count<Container>> works{ uninitialized, worker_count };
			for (const auto tid : iota_up(worker_count))
			{
				if constexpr ($Empty<Action>)CTOR(works[tid]){&*iNext, container.begin(), range_size,          tid, &stop...};
				else                         CTOR(works[tid]){&*iNext, container.begin(), range_size, &action, tid, &stop...};
				CTOR(threads[tid])
				{
					[work = &works[tid]] LAMBDA_INLINE
					{
						for (;;)
						{
							if constexpr (has_stop)if (work->pStop->load(std::memory_order_relaxed)) [[unlikely]] break;
							const auto idx{ work->pINext->fetch_add(1, std::memory_order_relaxed) };
							if (idx >= work->range_size) [[unlikely]] break;
							if constexpr ( $Empty<Action>)Action{}        (*(work->pFirst + static_cast<Index>(idx)), work->tid);
							else                          (*work->pAction)(*(work->pFirst + static_cast<Index>(idx)), work->tid);
						}
					}
				};
			}
			join(threads);
		}
		else
		{
			Work work{[&]LAMBDA_INLINE -> Work
			{
				if constexpr ($Empty<Action>)return { &*iNext, container.begin(), range_size,          &stop... };
				else                         return { &*iNext, container.begin(), range_size, &action, &stop... };
			}()};
			for (Windows::Thread& thread : threads)
				CTOR(thread)
				{
					[&work] LAMBDA_INLINE
					{
						for (;;)
						{
							if constexpr (has_stop)if (work.pStop->load(std::memory_order_relaxed)) [[unlikely]] break;
							const auto idx{ work.pINext->fetch_add(1, std::memory_order_relaxed) };
							if (idx >= work.range_size) [[unlikely]] break;
							if constexpr ($Empty<Action>)Action{}       (*(work.pFirst + static_cast<Index>(idx)));
							else                         (*work.pAction)(*(work.pFirst + static_cast<Index>(idx)));
						}
					}
				};
			join(threads);
		}
	}
}
INLINE void parallel_for(auto&& container, auto&& action, ThreadCount worker_limit = Windows::cpu_core_count())noexcept
requires requires{parallel_for_impl(FWD(container), action, worker_limit); }
{
	parallel_for_impl(FWD(container), action, worker_limit);
}
INLINE void parallel_for(const std::atomic<bool>& stop, auto&& container, auto&& action, ThreadCount worker_limit = Windows::cpu_core_count())noexcept
requires requires{parallel_for_impl(FWD(container), action, worker_limit, stop); }
{
	parallel_for_impl(FWD(container), action, worker_limit, stop);
}
INLINE void parallel_reduce(auto&& container, $Callable<> auto&& init, auto&& action, auto&& finalize, ThreadCount worker_limit = Windows::cpu_core_count())noexcept
requires requires(std::remove_reference_t<decltype(init())> counter)
{
	action(counter, *(container.begin() + container.size()));
	finalize(counter);
}
{
	ASSERT(worker_limit <= max_thread_count);
	using Container = std::remove_reference_t<decltype(container)>;//can be const/volatile
	using Init      = std::remove_reference_t<decltype(init)>;     //can be const/volatile
	using Action    = std::remove_reference_t<decltype(action)>;   //can be const/volatile
	using Finalize  = std::remove_reference_t<decltype(finalize)>; //can be const/volatile
	using Counter   = std::remove_reference_t<decltype(init())>;
	using Index     = Parallel::Index<Container>;
	using Work      = Parallel::Reduce::Work<Container, Init, Action, Finalize, !$Empty<Init>, !$Empty<Action>, !$Empty<Finalize>, !$FixSized<Container>>;
	if constexpr ($FixSized<Container>)
	{
		static constexpr Index range_size{ static_size<Container> };
		if constexpr (range_size != 0)ASSERT(worker_limit);
		if constexpr (range_size == 1)
		{
			Counter counter{ init() };
			action(counter, *container.begin());
			finalize(counter);
		}
		else if constexpr (range_size > 1)
		{
			Aligned<std::atomic<u64>, std::hardware_destructive_interference_size> iNext{};//because it could reach (worker_limit + range_size), and overflow u32
			SpinLock lock;
			const auto worker_count{ Algo::min(worker_limit, range_size) };
			StaticVector<Windows::Thread, Parallel::max_worker_count<Container>> threads{ uninitialized, worker_count };
			Work work{[&]LAMBDA_INLINE -> Work
			{
				/* */if constexpr ( $Empty<Init> &&  $Empty<Action> &&  $Empty<Finalize>)return {&*iNext, container.begin(), &lock                           };
				else if constexpr ( $Empty<Init> &&  $Empty<Action> && !$Empty<Finalize>)return {&*iNext, container.begin(), &lock,                 &finalize};
				else if constexpr ( $Empty<Init> && !$Empty<Action> &&  $Empty<Finalize>)return {&*iNext, container.begin(), &lock,        &action           };
				else if constexpr ( $Empty<Init> && !$Empty<Action> && !$Empty<Finalize>)return {&*iNext, container.begin(), &lock,        &action, &finalize};
				else if constexpr (!$Empty<Init> &&  $Empty<Action> &&  $Empty<Finalize>)return {&*iNext, container.begin(), &lock, &init                    };
				else if constexpr (!$Empty<Init> &&  $Empty<Action> && !$Empty<Finalize>)return {&*iNext, container.begin(), &lock, &init         , &finalize};
				else if constexpr (!$Empty<Init> && !$Empty<Action> &&  $Empty<Finalize>)return {&*iNext, container.begin(), &lock, &init, &action           };
				else if constexpr (!$Empty<Init> && !$Empty<Action> && !$Empty<Finalize>)return {&*iNext, container.begin(), &lock, &init, &action, &finalize};
			}()};
			for (Windows::Thread& thread : threads)
				CTOR(thread)
				{
					[&work] LAMBDA_INLINE
					{
						auto idx{ work.pINext->fetch_add(1, std::memory_order_relaxed) };
						if (idx >= range_size) [[unlikely]] return;
						Counter counter{ [&]LAMBDA_INLINE -> Counter
						{
							if constexpr ($Empty<Init>)return Init{}       ();
							else                       return (*work.pInit)();
						}() };
						for (;;)
						{
							if constexpr ($Empty<Action>)Action{}       (counter, *(work.pFirst + static_cast<Index>(idx)));
							else                         (*work.pAction)(counter, *(work.pFirst + static_cast<Index>(idx)));
							idx = work.pINext->fetch_add(1, std::memory_order_relaxed);
							if (idx >= range_size) [[unlikely]] break;
						}
						work.pLock->lock();
						if constexpr ($Empty<Finalize>)Finalize{}       (counter);
						else                           (*work.pFinalize)(counter);
						work.pLock->unlock();
					}
				};
			join(threads);
		}
	}
	else
	{
		const Index range_size{ container.size() };
		if (!range_size) [[unlikely]] return;
		ASSERT(worker_limit);
		Aligned<std::atomic<u64>, std::hardware_destructive_interference_size> iNext{};//because it could reach (worker_limit + range_size), and overflow u32
		SpinLock lock;
		const auto worker_count{ Algo::min(worker_limit, range_size) };
		StaticVector<Windows::Thread, Parallel::max_worker_count<Container>> threads{ uninitialized, worker_count };
		Work work{[&]LAMBDA_INLINE -> Work
		{
			/* */if constexpr ( $Empty<Init> &&  $Empty<Action> &&  $Empty<Finalize>)return {&*iNext, container.begin(), &lock,                            range_size };
			else if constexpr ( $Empty<Init> &&  $Empty<Action> && !$Empty<Finalize>)return {&*iNext, container.begin(), &lock,                 &finalize, range_size };
			else if constexpr ( $Empty<Init> && !$Empty<Action> &&  $Empty<Finalize>)return {&*iNext, container.begin(), &lock,        &action,            range_size };
			else if constexpr ( $Empty<Init> && !$Empty<Action> && !$Empty<Finalize>)return {&*iNext, container.begin(), &lock,        &action, &finalize, range_size };
			else if constexpr (!$Empty<Init> &&  $Empty<Action> &&  $Empty<Finalize>)return {&*iNext, container.begin(), &lock, &init,                     range_size };
			else if constexpr (!$Empty<Init> &&  $Empty<Action> && !$Empty<Finalize>)return {&*iNext, container.begin(), &lock, &init         , &finalize, range_size };
			else if constexpr (!$Empty<Init> && !$Empty<Action> &&  $Empty<Finalize>)return {&*iNext, container.begin(), &lock, &init, &action,            range_size };
			else if constexpr (!$Empty<Init> && !$Empty<Action> && !$Empty<Finalize>)return {&*iNext, container.begin(), &lock, &init, &action, &finalize, range_size };
		}()};
		for (Windows::Thread& thread : threads)
			CTOR(thread)
			{
				[&work] LAMBDA_INLINE
				{
					auto idx{ work.pINext->fetch_add(1, std::memory_order_relaxed) };
					if (idx >= work.range_size) [[unlikely]] return;
					Counter counter{ [&]LAMBDA_INLINE -> Counter
					{
						if constexpr ($Empty<Init>)return Init{}       ();
						else                       return (*work.pInit)();
					}() };
					for (;;)
					{
						if constexpr ($Empty<Action>)Action{}       (counter, *(work.pFirst + static_cast<Index>(idx)));
						else                         (*work.pAction)(counter, *(work.pFirst + static_cast<Index>(idx)));
						idx = work.pINext->fetch_add(1, std::memory_order_relaxed);
						if (idx >= work.range_size) [[unlikely]] break;
					}
					work.pLock->lock();
					if constexpr ($Empty<Finalize>)Finalize{}       (counter);
					else                           (*work.pFinalize)(counter);
					work.pLock->unlock();
				}
			};
		join(threads);
	}
}

[[nodiscard]] INLINE auto parallel_find_map(auto&& container, auto&& action, ThreadCount worker_limit = Windows::cpu_core_count())noexcept -> Parallel::FindMap::Optional<std::remove_reference_t<decltype(container)>, std::remove_reference_t<decltype(action)>>
requires
(
	requires { { action(*(container.begin() + container.size())                           ) } -> $Optional; } !=
	requires { { action(*(container.begin() + container.size()), std::declval<StopToken>()) } -> $Optional; }
)
{
	ASSERT(worker_limit <= max_thread_count);
	using Container  = std::remove_reference_t<decltype(container)>;//can be const/volatile
	using Action     = std::remove_reference_t<decltype(action)>;   //can be const/volatile
	using Index      = Parallel::Index<Container>;
	using Work       = Parallel::FindMap::Work    <Container, Action, !$Empty<Action>, !$FixSized<Container>>;
	using Optional   = Parallel::FindMap::Optional<Container, Action>;
	static constexpr bool requires_stop        { requires                            { action(*container.begin(), std::declval<StopToken>()); } };
	static constexpr bool has_unchecked_emplace{ requires(Work work, Optional result){ work.pResult->unchecked_emplace(MOV(*result)); } };
	if constexpr ($FixSized<Container>)
	{
		static constexpr Index range_size{ static_size<Container> };
		if constexpr (range_size != 0)ASSERT(worker_limit);
		/* */if constexpr (range_size == 0)return Optional{};
		else if constexpr (range_size == 1)
		{
			if constexpr (!requires_stop){                    return action(*container.begin()                   ); }
			else                         { StopSource stop{}; return action(*container.begin(), StopToken{ stop }); }
		}
		else if constexpr (range_size >  1)
		{
			Aligned<std::atomic<u64>, std::hardware_destructive_interference_size> iNext{};//because it could reach (worker_limit + range_size), and overflow u32
			StopSource stop{};
			Optional result{};
			const auto worker_count{ Algo::min(worker_limit, range_size) };
			StaticVector<Windows::Thread, Parallel::max_worker_count<Container>> threads{ uninitialized, worker_count };
			Work work{[&]LAMBDA_INLINE -> Work
			{
				if constexpr ($Empty<Action>)return {&*iNext, &result, container.begin(), &stop         };
				else                         return {&*iNext, &result, container.begin(), &stop, &action};
			}()};
			for (Windows::Thread& thread : threads)
				CTOR(thread)
				{
					[&work] LAMBDA_INLINE
					{
						for (;;)
						{
							if (work.pStop->requested()) [[unlikely]] break;
							const auto idx{ work.pINext->fetch_add(1, std::memory_order_relaxed) };
							if (idx >= range_size) [[unlikely]] break;
							if (Optional result{ [&]LAMBDA_INLINE
							{
								/* */if constexpr ( $Empty<Action> && !requires_stop)return Action{}       (*(work.pFirst + static_cast<Index>(idx)));
								else if constexpr ( $Empty<Action> &&  requires_stop)return Action{}       (*(work.pFirst + static_cast<Index>(idx)), StopToken{ *work.pStop });
								else if constexpr (!$Empty<Action> && !requires_stop)return (*work.pAction)(*(work.pFirst + static_cast<Index>(idx)));
								else if constexpr (!$Empty<Action> &&  requires_stop)return (*work.pAction)(*(work.pFirst + static_cast<Index>(idx)), StopToken{ *work.pStop });
							}() }) [[unlikely]]
							{
								if (work.pStop->request()) [[likely]]
								{
									if constexpr(has_unchecked_emplace)work.pResult->unchecked_emplace(MOV(*result));
									else                               work.pResult->emplace          (MOV(*result));
								}
								break;
							}
						}
					}
				};
			join(threads);
			return result;
		}
	}
	else
	{
		const Index range_size{ container.size() };
		if (!range_size) [[unlikely]] return Optional{};
		ASSERT(worker_limit);
		Aligned<std::atomic<u64>, std::hardware_destructive_interference_size> iNext{};//because it could reach (worker_limit + range_size), and overflow u32
		StopSource stop{};
		Optional result{};
		const auto worker_count{ Algo::min(worker_limit, range_size) };
		StaticVector<Windows::Thread, Parallel::max_worker_count<Container>> threads{ uninitialized, worker_count };
		Work work{[&]LAMBDA_INLINE -> Work
		{
			if constexpr ($Empty<Action>)return { &*iNext, &result, container.begin(), &stop         , range_size };
			else                         return { &*iNext, &result, container.begin(), &stop, &action, range_size };
		}()};
		for (Windows::Thread& thread : threads)
			CTOR(thread)
			{
				[&work] LAMBDA_INLINE
				{
					for (;;)
					{
						if (work.pStop->requested()) [[unlikely]] break;
						const auto idx{ work.pINext->fetch_add(1, std::memory_order_relaxed) };
						if (idx >= work.range_size) [[unlikely]] break;
						if (Optional result{ [&]LAMBDA_INLINE
						{
							/* */if constexpr ( $Empty<Action> && !requires_stop)return Action{}       (*(work.pFirst + static_cast<Index>(idx)));
							else if constexpr ( $Empty<Action> &&  requires_stop)return Action{}       (*(work.pFirst + static_cast<Index>(idx)), StopToken{ *work.pStop });
							else if constexpr (!$Empty<Action> && !requires_stop)return (*work.pAction)(*(work.pFirst + static_cast<Index>(idx)));
							else if constexpr (!$Empty<Action> &&  requires_stop)return (*work.pAction)(*(work.pFirst + static_cast<Index>(idx)), StopToken{ *work.pStop });
						}() }) [[unlikely]]
						{
							if (work.pStop->request()) [[likely]]
							{
								if constexpr(has_unchecked_emplace)work.pResult->unchecked_emplace(MOV(*result));
								else                               work.pResult->emplace          (MOV(*result));
							}
							break;
						}
					}
				}
			};
		join(threads);
		return result;
	}
}
INLINE void parallel_work(auto&& initial_task, auto&& action, ThreadCount worker_limit = Windows::cpu_core_count()) noexcept
requires requires(Parallel::Work::SingleContext ctx){ action(MOV(initial_task), ctx); }
{
	ASSERT(worker_limit && worker_limit <= max_thread_count);
	using Task    = std::remove_cvref_t<decltype(initial_task)>;
	using Action  = std::remove_reference_t<decltype(action)>;
	using Shared  = Parallel::Work::Shared<Task>;
	using Context = Parallel::Work::Context<Task>;
	using Single  = Parallel::Work::SingleContext;
	using Work    = Parallel::Work::Work<Task, Action, !$Empty<Action>>;
	if constexpr (max_thread_count == 1)
	{
		Single single;
		action(MOV(initial_task), single);
	}
	else
	{
		Shared shared{ worker_limit };
		Work work{ [&]LAMBDA_INLINE -> Work
		{
			if constexpr ($Empty<Action>)return { &shared          };
			else                         return { &shared, &action };
		}() };
		StaticVector<Windows::Thread, max_thread_count - 1> threads{ uninitialized, static_cast<ThreadCount>(worker_limit - 1) };
		for (Windows::Thread& thread : threads)
			CTOR(thread)
			{
				[&work]LAMBDA_INLINE
				{
					if (Opt<Task> first{ work.pShared->first_task() })
					{
						Context ctx{ *work.pShared };
						if constexpr ($Empty<Action>)Action{}       (MOV(*first), ctx);
						else                         (*work.pAction)(MOV(*first), ctx);
						while (Opt<Task> task{ work.pShared->next_task() })
						{
							if constexpr ($Empty<Action>)Action{}       (MOV(*task), ctx);
							else                         (*work.pAction)(MOV(*task), ctx);
						}
					}
				}
			};
		Context ctx{ shared };
		action(MOV(initial_task), ctx);
		while (Opt<Task> task{ shared.next_task() })
			action(MOV(*task), ctx);
		Windows::join(threads);
	}
}
PRAGMA_GCC(GCC diagnostic pop);
PRAGMA_MSVC(warning(pop));