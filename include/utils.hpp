#pragma once

#include <chrono>
#include <string>
#include <string_view>

namespace tsnek::ansi
{
    // Screen manipulation.
    inline constexpr std::string_view clear_screen = "\x1b[2J";
    inline constexpr std::string_view clear_scrollback = "\x1b[3J";
    inline constexpr std::string_view enter_screen = "\x1b[?1049h";
    inline constexpr std::string_view leave_screen = "\x1b[?1049l";

    // Cursor manipulation.
    inline constexpr std::string_view cursor_home = "\x1b[H";
    inline constexpr std::string_view cursor_position = "\x1b[{};{}H";
    inline constexpr std::string_view hide_cursor = "\x1b[?25l";
    inline constexpr std::string_view show_cursor = "\x1b[?25h";

    // Colors (256-color palette).
    inline constexpr std::string_view foreground_color = "\x1b[38;5;{}m";
    inline constexpr std::string_view background_color = "\x1b[48;5;{}m";

    // True colors (RGB).
    inline constexpr std::string_view foreground_rgb = "\x1b[38;2;{};{};{}m";
    inline constexpr std::string_view background_rgb = "\x1b[48;2;{};{};{}m";

    // Text attributes.
    inline constexpr std::string_view bold = "\x1b[1m";
    inline constexpr std::string_view dim = "\x1b[2m";
    inline constexpr std::string_view italic = "\x1b[3m";
    inline constexpr std::string_view underline = "\x1b[4m";
    inline constexpr std::string_view reverse = "\x1b[7m";

    // Reset attributes.
    inline constexpr std::string_view reset = "\x1b[0m";
    inline constexpr std::string_view reset_foreground = "\x1b[39m";
    inline constexpr std::string_view reset_background = "\x1b[49m";

} // namespace tsnek::ansi

namespace tsnek
{
    struct position
    {
        int x;
        int y;

        constexpr bool operator==(const position&) const noexcept = default;
    };

    // Game settings.
    inline constexpr int initial_length = 5;

    inline constexpr auto tick_duration = std::chrono::milliseconds(150);
    inline constexpr auto min_tick_duration = std::chrono::milliseconds(40);
    inline constexpr auto speed_increment = std::chrono::milliseconds(5);

    inline constexpr int cell_width = 2;

    // Game elements.
    inline constexpr std::string_view block = "\x1b[97m██";
    inline constexpr std::string_view head = "\x1b[92m██";
    inline constexpr std::string_view food = "🍎";
    inline constexpr std::string_view empty = " ";

    // Game logo.
    // clang-format off
    inline constexpr std::array<std::string_view, 5> logo = {
	"#####  #####  #   #  #####  #   #",
	"  #    #      ##  #  #      #  # ",
	"  #    #####  # # #  ####   ###  ",
	"  #        #  #  ##  #      #  # ",
	"  #    #####  #   #  #####  #   #"
    };
    // clang-format on

    // Game information.
    inline constexpr std::string_view title = "tsnek";
    inline constexpr std::string_view slogan = "Just one more apple.";
    inline constexpr std::string_view version = "0.1.0";

    // Menu colors.
    inline constexpr int logo_color = 156;
    inline constexpr int error_color = 217;
    inline constexpr int text_color = 230;
} // namespace tsnek

// * operator overload to do some fancy stuff with constant strings in constants.hpp
inline std::string operator*(std::string_view str, int count)
{
    std::string result;

    for (int i = 0; i < count; ++i)
        result += str;

    return result;
}

// + operator overload for std::string and std::string_view type values.
inline std::string operator+(std::string_view a, std::string_view b)
{
    return a + b;
}

inline std::string operator+(std::string a, std::string_view b)
{
    return a + std::string(b);
}
