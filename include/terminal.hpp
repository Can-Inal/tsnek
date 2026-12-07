#pragma once

#include "snake.hpp"
#include "utils.hpp"

#include <optional>
#include <string>
#include <string_view>
#include <termios.h>

namespace tsnek
{
    class terminal
    {
    public:
        explicit terminal(int color);
        ~terminal();

        void clear(int color);

        void begin_frame();
        void end_frame();

        void draw(const snake& snake);
        void draw(position pos, std::string_view frame);
        void draw(int score);
        void draw(position pos);
        void draw(int row, std::string_view text, int color = 230);

        [[nodiscard]] position size() const;
        [[nodiscard]] std::optional<char> poll(int timeout = 0);

        terminal(const terminal&) = delete;
        terminal& operator=(const terminal&) = delete;

    private:
        int m_background;
        std::string m_buffer;
        termios m_original;
    };
} // namespace tsnek
