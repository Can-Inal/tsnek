#pragma once

#include "utils.hpp"

#include <deque>

namespace tsnek
{
    class snake
    {
    public:
        snake(const position& pos, int length = tsnek::initial_length);

        void move();
        void grow();
        void set_direction(char direction);

        [[nodiscard]] const std::deque<position>& body() const noexcept;
        [[nodiscard]] std::size_t length() const noexcept;
        [[nodiscard]] position head() const noexcept;
        [[nodiscard]] position tail() const noexcept;
        [[nodiscard]] bool collides_with_self() const noexcept;

    private:
        std::deque<position> m_body;
        char m_direction = 's';
        int m_pending_growth = 0;
    };
} // namespace tsnek
