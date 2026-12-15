#pragma once

#ifdef PROBARE_DEBUG

#ifdef _WIN32
#include <intrin.h>
#define PROBARE_DEBUG_BREAK() __debugbreak()
#elif defined(__linux__)
#include <csignal>
#define PROBARE_DEBUG_BREAK() raise(SIGTRAP)
#else
#define PROBARE_DEBUG_BREAK() ((void)0)
#endif

#else

#define PROBARE_DEBUG_BREAK()

#endif
