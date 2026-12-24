#pragma once
#include "BasicTypes.h"
#include "Compact.h"
#include "Concepts/Same.h"
template<class T, class...Ts>
requires(1 == (... + usize{ $Same<T, Ts> }))
constexpr Compact<sizeof...(Ts)> index_of_type{ [] static
{
	Compact<sizeof...(Ts)> result{};
	(void)((!$Same<T, Ts> ? (++result, true) : false)&&...);
	return result;
}() };