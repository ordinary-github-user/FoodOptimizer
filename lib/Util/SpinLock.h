#pragma once
#include <atomic>
#include <immintrin.h>
#include <new>
#include "Inline.h"
#include "Macro/Pragma.h"
PRAGMA_GCC(GCC diagnostic push);PRAGMA_GCC(GCC diagnostic ignored "-Winterference-size");
PRAGMA_MSVC(warning(push));PRAGMA_MSVC(warning(disable : 4324));//warning C4324: 'SpinLock': structure was padded due to alignment specifier
struct alignas(std::hardware_destructive_interference_size) SpinLock
{
    std::atomic<bool> m_locked{};

    INLINE bool try_lock()noexcept
    {
        return !m_locked.exchange(true, std::memory_order_acquire);
    }
	INLINE void lock()noexcept
	{
		for (;;)
		{
			if (try_lock()) [[likely]]
				return;
			while (m_locked.load(std::memory_order_relaxed))
				_mm_pause();
		}
	}

    INLINE void unlock()noexcept
    {
        m_locked.store(false, std::memory_order_release);
    }
};
PRAGMA_GCC(GCC diagnostic pop);
PRAGMA_MSVC(warning(pop));