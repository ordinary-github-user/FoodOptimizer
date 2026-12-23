#pragma once
#include "BasicTypes.h"
#include "Concepts/Reference.h"
#include "Macro/MovForward.h"
#include "Macro/Pragma.h"
#include "Traits/Like.h"
PRAGMA_MSVC(warning(push));PRAGMA_MSVC(warning(disable : 4324));
template<$NotCvref T, usize alignment>
struct alignas(alignment) Aligned
{
	T value;
	template<class Self>constexpr Like   <Self, T>operator* (this Self&& self)noexcept{ return FWD_LIKE(self, self.value); }
	template<class Self>constexpr Like   <Self, T>operator()(this Self&& self)noexcept{ return FWD_LIKE(self, self.value); }
	template<class Self>constexpr LikePtr<Self, T>operator->(this Self&& self)noexcept{ return __builtin_addressof(self.value); }
};
PRAGMA_MSVC(warning(pop));