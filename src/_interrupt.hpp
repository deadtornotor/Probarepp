#pragma once

#if defined(__linux__)
#include <csignal>
#endif

namespace probare
{
    class InterruptGuard {
      public:
        InterruptGuard();
        ~InterruptGuard();

        InterruptGuard(const InterruptGuard &) = delete;
        InterruptGuard &operator=(const InterruptGuard &) = delete;

      private:
#if defined(__linux__)
        struct sigaction m_previous{};
#endif
    };

    // True once the first SIGINT has been received: the stop request.
    bool stop_requested();

} // namespace probare
