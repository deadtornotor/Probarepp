#include "_interrupt.hpp"

#if defined(__linux__)

#include <atomic>
#include <csignal>

namespace
{
    // Stop request set by the SIGINT handler.
    std::atomic_flag interrupted{};

    void handler(int)
    {
        if (interrupted.test_and_set()) {
            // Second SIGINT: restore the default handler and re-raise so the
            // process dies even when a hung test cannot observe the stop.
            struct sigaction default_action{};
            sigemptyset(&default_action.sa_mask);
            default_action.sa_handler = SIG_DFL;
            sigaction(SIGINT, &default_action, nullptr);
            raise(SIGINT);
        }
    }

} // namespace

namespace probare
{
    InterruptGuard::InterruptGuard()
    {
        interrupted.clear();

        struct sigaction install{};
        sigemptyset(&install.sa_mask);
        install.sa_handler = handler;
        sigaction(SIGINT, &install, &m_previous);
    }

    InterruptGuard::~InterruptGuard()
    {
        sigaction(SIGINT, &m_previous, nullptr);
    }

    bool stop_requested()
    {
        return interrupted.test();
    }

} // namespace probare

#else

namespace probare
{
    // TODO: SIGINT is not intercepted. Keeps its platform-default behavior.
    InterruptGuard::InterruptGuard() = default;
    InterruptGuard::~InterruptGuard() = default;

    bool stop_requested()
    {
        return false;
    }
} // namespace probare

#endif
