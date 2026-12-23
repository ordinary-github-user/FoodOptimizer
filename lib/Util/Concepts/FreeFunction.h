#pragma once
#include <utility>
template<class T>
concept $FreeFunction = requires{+std::declval<T>(); };