#pragma once
#include "Compact.h"
#if !defined(MAX_THREAD_COUNT)
	#define MAX_THREAD_COUNT 192//AMD Ryzen™ Threadripper™ PRO 9995WX
#endif
static_assert(MAX_THREAD_COUNT <= u32(-1));
static_assert(MAX_THREAD_COUNT >=      1 );
using ThreadCount = Compact<MAX_THREAD_COUNT>;
constexpr ThreadCount max_thread_count{ compact<MAX_THREAD_COUNT> };