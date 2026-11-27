#include "Game.h"

int main()
{
    // keep startup tiny and let Game own the rest
    Game gameMain;
    gameMain.Run();
    return 0;
}
