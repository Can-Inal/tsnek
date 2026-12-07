#include "game.hpp"

int main(int argc, char* argv[])
{
    auto game = tsnek::game();
    return game.run();
}
