#pragma once
#include <atomic>
#include <new>
#include "Inline.h"
#include "Macro/Pragma.h"
PRAGMA_GCC(GCC diagnostic push);PRAGMA_GCC(GCC diagnostic ignored "-Winterference-size");
PRAGMA_MSVC(warning(push));PRAGMA_MSVC(warning(disable : 4324));
struct alignas(std::hardware_destructive_interference_size) StopSource
{
private:
    std::atomic<bool> m_stop{};
public:
	INLINE StopSource()noexcept = default;
    INLINE bool request  ()       noexcept { return !m_stop.exchange(true, std::memory_order_relaxed); }
    INLINE bool requested() const noexcept { return  m_stop.load    (      std::memory_order_relaxed); }
};
PRAGMA_GCC(GCC diagnostic pop);
PRAGMA_MSVC(warning(pop));

struct StopToken
{
private:
	const StopSource& m_stop;
public:
	INLINE StopToken(const StopSource& stop)noexcept: m_stop{ stop }{}
	INLINE explicit operator bool()const noexcept { return m_stop.requested(); }
};