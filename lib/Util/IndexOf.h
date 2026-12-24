#pragma once
#include <utility>
namespace details
{
	template<class>
	struct IndexOfImpl;

	template<class T>
	requires(requires(const T x) { x.size(); })
	struct IndexOfImpl<T>
	{
		using type = std::remove_cvref_t<decltype(std::declval<T>().size())>;
	};
}
template<class T>
using IndexOf = details::IndexOfImpl<std::remove_cvref_t<T>>::type;