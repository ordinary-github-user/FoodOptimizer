#pragma once
#include <utility>
template<class T>
concept $RegisterSizedCopiableFunctor = sizeof(std::remove_cvref_t<T>) <= sizeof(void*) && __is_trivially_copyable(std::remove_cvref_t<T>);