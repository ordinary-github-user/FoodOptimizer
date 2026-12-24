#pragma once
#include "Concat.h"
#define IF0(...)
#define IF1(...) __VA_ARGS__
#define IF(x,...) CAT(IF,x)(__VA_ARGS__)