#pragma once
#include "../Concepts/Sig.h"
#include "../ElementOf.h"
#include "../Inline.h"
#include "../Macro/MovForward.h"
namespace Algo
{
	template<class Container>
	INLINE constexpr bool contain(Container&& container, const ElementOf<Container>& value)noexcept
	{
		for (auto&& entry : FWD(container))
			if (FWD(entry) == value)
				return true;
		return false;
	}

	template<class Container>
	INLINE constexpr bool contain_if(Container&& container, $Sig<bool(const ElementOf<Container>)> auto&& match)noexcept
	{
		for (auto&& entry : FWD(container))
			if (match(FWD(entry)))
				return true;
		return false;
	}
}