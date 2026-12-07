#pragma once

#include <chrono>

namespace tsnek
{
    class timer
    {
        using clock = std::chrono::steady_clock;

    public:
        explicit timer(std::chrono::milliseconds interval);

        [[nodiscard]] int timeout() const;
        [[nodiscard]] bool ready() const;

        void set_interval(std::chrono::milliseconds interval);
        void advance();

    private:
        std::chrono::milliseconds m_interval;
        clock::time_point m_next_tick;
    };
} // namespace tsnek
