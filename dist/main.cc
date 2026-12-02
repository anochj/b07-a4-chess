#include "Game.h"
#include "CommandHandler.h"
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    srand(time(nullptr));
    Game game;
    CommandHandler handler{game};
    handler.run();

    return 0;
}
