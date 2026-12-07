#include "snake.hpp"

#include "utils.hpp"

#include <algorithm>
#include <ranges>

namespace tsnek
{

    snake::snake(const position& pos, int length)
    {
        for (int i = 0; i < length; ++i)
        {
            m_body.push_back({pos.x - i, pos.y});
        }
    }

    void snake::move()
    {
        auto new_head = head();

        switch (m_direction)
        {
        case 'w':
            new_head.x -= 1;
            break;
        case 'a':
            new_head.y -= 1;
            break;
        case 's':
            new_head.x += 1;
            break;
        case 'd':
            new_head.y += 1;
            break;

        default:
            return;
        }

        m_body.push_front(new_head);

        if (m_pending_growth > 0)
            --m_pending_growth;
        else
            m_body.pop_back();
    }

    void snake::grow()
    {
        ++m_pending_growth;
    }

    void snake::set_direction(char direction)
    {
        switch (direction)
        {
        case 'w':
        case 'a':
        case 's':
        case 'd':
            m_direction = direction;
            break;

        default:
            break;
        }
    }

    [[nodiscard]] const std::deque<position>& snake::body() const noexcept
    {
        return m_body;
    }

    [[nodiscard]] std::size_t snake::length() const noexcept
    {
        return m_body.size();
    }

    [[nodiscard]] position snake::head() const noexcept
    {
        return m_body.front();
    }

    [[nodiscard]] position snake::tail() const noexcept
    {
        return m_body.back();
    }

    [[nodiscard]] bool snake::collides_with_self() const noexcept
    {
        // if m_body without first item contains the same position as head again then self collision.
        return std::ranges::contains(m_body | std::views::drop(1), head());
    }

} // namespace tsnek
