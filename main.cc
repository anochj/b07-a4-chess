#include "core/Game.h"
#include "commands/CommandHandler.h"

int main() {
    Game game;
    CommandHandler handler{game};
    handler.run();

    return 0;
}
