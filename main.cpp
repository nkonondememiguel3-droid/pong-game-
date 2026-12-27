#include <cstdlib>
#include <exception>
#include <iostream>

#include "game.h"

int main() {
    try {
        GameState gameState{800, 600};

        gameState.run();
    } catch (const std::exception& e) {
        std::cerr << "[main]: an error occured while running the program. error: \n\t" << e.what()
                  << '\n';

        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

