#pragma once

#include "snake.hpp"
#include "terminal.hpp"

namespace tsnek
{
    class game
    {
    public:
        game();

        int run();

    private:
        void handle_input(int timeout);
        void update();
        void render();
        void reset();

        [[nodiscard]] position generate_food();

        [[nodiscard]] bool collides_with_wall() const;
        [[nodiscard]] bool check_collision() const;

        [[nodiscard]] bool game_over();
        [[nodiscard]] std::chrono::milliseconds movement_interval() const;

    private:
        std::unique_ptr<terminal> m_terminal;
        snake m_snake;
        position m_food;
        bool m_running = true;
        bool m_quit_requested = false;
        int m_score = 0;
    };
} // namespace tsnek
