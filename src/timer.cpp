#include "timer.hpp"

namespace tsnek
{
    timer::timer(std::chrono::milliseconds interval) : m_interval(interval), m_next_tick(clock::now())
    {
    }

    [[nodiscard]] int timer::timeout() const
    {
        const auto remaining = std::chrono::ceil<std::chrono::milliseconds>(m_next_tick - clock::now());

        return remaining.count() > 0 ? static_cast<int>(remaining.count()) : 0;
    }

    [[nodiscard]] bool timer::ready() const
    {
        return clock::now() >= m_next_tick;
    }

    void timer::set_interval(std::chrono::milliseconds interval)
    {
        m_interval = interval;
    }

    void timer::advance()
    {
        m_next_tick += m_interval;

        const auto now = clock::now();

        if (m_next_tick <= now)
            m_next_tick = now + m_interval;
    }

} // namespace tsnek
