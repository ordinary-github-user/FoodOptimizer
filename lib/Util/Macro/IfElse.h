#pragma once
#include "Concat.h"
#include "Deparen.h"
#include "If.h"
#define IF_ELSE0(a,b) DEPAREN(b)
#define IF_ELSE1(a,b) DEPAREN(a)
#define IF_ELSE(x,a,b) CAT(IF_ELSE,x)(a,b)