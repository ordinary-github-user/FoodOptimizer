#pragma once
#include "../Concepts/LinearContainer.h"
#include "../Concepts/Sig.h"
#include "../ElementOf.h"
#include "../IndexTypeOf.h"
namespace Algo
{
	constexpr auto count_if($LinearContainer auto&& elements, auto&& match)noexcept -> IndexOf<decltype(elements)>
	requires($Sig<decltype(match), bool(const ElementOf<decltype(elements)>)>)
	{
		IndexOf<decltype(elements)> result{};
		for (const auto& x: elements)
			if (match(x))
				++result;
		return result;
	}
}