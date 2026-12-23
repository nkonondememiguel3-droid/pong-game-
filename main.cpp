#include <cstdlib>
#include <exception>
#include <iostream>

#include "game.h"

int main() {
    try {
        GameState gameState{800, 650};

        gameState.run();
    } catch (const std::exception& e) {
        std::cerr << "an error occured while running the program. error: " << e.what() << '\n';

        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

