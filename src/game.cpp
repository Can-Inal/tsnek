#include "game.hpp"

#include "terminal.hpp"
#include "timer.hpp"

#include <algorithm>
#include <random>

namespace tsnek
{
    game::game() : m_terminal(std::make_unique<terminal>(103)), m_snake({10, 10})
    {
        m_food = generate_food();
    }

    int game::run()
    {
        do
        {
            reset();

            timer tick(tsnek::tick_duration);

            while (m_running)
            {
                handle_input(tick.timeout());

                if (!m_running)
                    break;

                if (!tick.ready())
                    continue;

                update();

                if (!m_running)
                    break;

                render();

                tick.set_interval(movement_interval());
                tick.advance();
            }

            if (m_quit_requested)
                return 0;
        }
        while (game_over());

        return 0;
    }

    void game::handle_input(int timeout)
    {
        if (auto key = m_terminal->poll(timeout))
        {
            if (*key == 'q')
            {
                m_quit_requested = true;
                m_running = false;
                return;
            }

            m_snake.set_direction(*key);
        }
    }

    void game::update()
    {
        m_snake.move();

        if (check_collision())
        {
            m_running = false;
            return;
        }

        if (m_snake.head() == m_food)
        {
            m_snake.grow();
            m_score++;

            m_food = generate_food();
        }
    }

    void game::render()
    {
        m_terminal->begin_frame();

        m_terminal->draw(m_snake);
        m_terminal->draw(m_food);
        m_terminal->draw(m_score);

        m_terminal->end_frame();
    }

    bool game::game_over()
    {
        const auto [rows, cols] = m_terminal->size();
        const int top = std::max(0, (rows - 16) / 2);

        m_terminal->begin_frame();

        for (std::size_t i = 0; i < logo.size(); ++i)
        {
            m_terminal->draw(top + static_cast<int>(i), logo[i], 156);
        }

        m_terminal->draw(top + 6, "G A M E  O V E R", 217);
        m_terminal->draw(top + 8, std::format("Final score: {}", m_score));

        m_terminal->draw(top + 11, "[R] Play again");
        m_terminal->draw(top + 12, "[Q] Quit game");

        m_terminal->draw(top + 15, slogan, 252);

        m_terminal->end_frame();

        while (true)
        {
            if (auto key = m_terminal->poll(-1))
            {
                switch (*key)
                {
                case 'r':
                case 'R':
                    return true;

                case 'q':
                case 'Q':
                    return false;
                }
            }
        }
    }

    void game::reset()
    {
        m_snake = snake({10, 10});
        m_score = 0;
        m_running = true;
        m_food = generate_food();
    }

    [[nodiscard]] position game::generate_food()
    {
        static std::mt19937 generator{std::random_device{}()};

        const auto [rows, cols] = m_terminal->size();

        std::uniform_int_distribution<int> x(1, rows - 2);
        std::uniform_int_distribution<int> y(1, cols - 2);

        position food;

        do
        {
            food = {x(generator), y(generator)};
        }
        while (std::ranges::contains(m_snake.body(), food));

        return food;
    }

    [[nodiscard]] bool game::collides_with_wall() const
    {
        const auto boundaries = m_terminal->size();
        const auto head = m_snake.head();

        return head.x < 0 || head.x >= boundaries.x || head.y < 0 || head.y >= boundaries.y;
    }

    [[nodiscard]] bool game::check_collision() const
    {
        return m_snake.collides_with_self() || collides_with_wall();
    }

    [[nodiscard]] std::chrono::milliseconds game::movement_interval() const
    {
        return std::max(min_tick_duration, tick_duration - speed_increment * m_score);
    }

} // namespace tsnek
