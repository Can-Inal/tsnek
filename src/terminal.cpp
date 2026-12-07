#include "terminal.hpp"

#include <algorithm>
#include <format>
#include <string>
#include <sys/ioctl.h>
#include <sys/poll.h>
#include <unistd.h>

namespace tsnek
{
    terminal::terminal(int color) : m_background(color)
    {
        this->clear(color);

        tcgetattr(STDIN_FILENO, &m_original);

        termios settings = m_original;

        settings.c_lflag &= ~(ICANON | ECHO);

        settings.c_cc[VMIN] = 0;
        settings.c_cc[VTIME] = 0;

        tcsetattr(STDIN_FILENO, TCSANOW, &settings);
    }

    terminal::~terminal()
    {
        tcsetattr(STDIN_FILENO, TCSANOW, &m_original);

        std::string buffer;

        buffer += ansi::reset;
        buffer += ansi::show_cursor;
        buffer += ansi::leave_screen;

        ::write(STDOUT_FILENO, buffer.data(), buffer.size());
    }

    void terminal::clear(int color)
    {
        m_background = color;

        auto background = std::format(ansi::background_color, color);

        background += ansi::clear_screen;
        background += ansi::clear_scrollback;
        background += ansi::cursor_home;
        background += ansi::hide_cursor;

        ::write(STDOUT_FILENO, background.data(), background.size());
    }

    void terminal::begin_frame()
    {
        m_buffer += std::format(ansi::background_color, m_background);
        m_buffer += ansi::clear_screen;
        m_buffer += ansi::cursor_home;
    }

    void terminal::end_frame()
    {
        ::write(STDOUT_FILENO, m_buffer.data(), m_buffer.size());

        // clear the frame buffer after writing it.
        m_buffer.clear();
    }

    void terminal::draw(const snake& snake)
    {
        auto body = snake.body();

        for (auto& cell : body)
        {
            draw(cell, block);
        }

        draw(snake.head(), tsnek::head);
    }

    void terminal::draw(position pos, std::string_view frame)
    {
        // move cursor to position.
        m_buffer += std::format(ansi::cursor_position, pos.x + 1, pos.y * cell_width + 1);

        // restore the background and foreground before each draw.
        m_buffer += std::format(ansi::background_color, m_background);
        m_buffer += std::format(ansi::foreground_color, 230);

        // put the frame.
        m_buffer += frame;
    }

    void terminal::draw(int score)
    {
        draw({2, 6}, std::format("Score: {}", score));
    }

    void terminal::draw(position pos)
    {
        draw(pos, food);
    }

    void terminal::draw(int row, std::string_view text, int color)
    {
        const auto [rows, cols] = size();

        // convert logical columns to actual terminal columns.
        const int width = cols * cell_width;

        // calculate the horizontal center.
        const int column = std::max(0, (width - static_cast<int>(text.size())) / 2);

        m_buffer += std::format(ansi::cursor_position, row + 1, column + 1);
        m_buffer += std::format(ansi::background_color, m_background);
        m_buffer += std::format(ansi::foreground_color, color);

        m_buffer += text;
    }

    [[nodiscard]] position terminal::size() const
    {
        winsize sz{};
        ::ioctl(STDIN_FILENO, TIOCGWINSZ, &sz);

        return {sz.ws_row, sz.ws_col / cell_width};
    }

    std::optional<char> terminal::poll(int timeout)
    {
        pollfd fd{.fd = STDIN_FILENO, .events = POLLIN, .revents = 0};

        if (::poll(&fd, 1, timeout) > 0 && (fd.revents & POLLIN))
        {
            char character;

            if (::read(STDIN_FILENO, &character, 1) == 1)
                return character;
        }

        return std::nullopt;
    }
} // namespace tsnek
