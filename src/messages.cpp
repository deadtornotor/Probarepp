#include "messages.hpp"

#include <iostream>

namespace probare
{
    std::mutex &message_mutex()
    {
        static std::mutex instance;
        return instance;
    }

    void send_message(const std::string &message_)
    {
        std::lock_guard<std::mutex> lock(message_mutex());
        std::cout << message_ << std::endl;
    }

    void send_error(const std::string &message_)
    {

        std::lock_guard<std::mutex> lock(message_mutex());
        std::cerr << message_ << std::endl;
    }
} // namespace probare
