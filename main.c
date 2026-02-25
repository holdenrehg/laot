#include "laot.h"
#include <stdio.h>

int main(void)
{
    things Things = (things) {};
    thing_ref PlayerIdx = AddThing(&Things, Player);
    GetThing(&Things, PlayerIdx)->Position.x = 5.2;
    GetThing(&Things, PlayerIdx)->Position.y = 10.1;

    printf("next empty: %d\n", FindEmpty(&Things));

    thing_ref Goblin1Idx = AddThing(&Things, Goblin);
    thing_ref Goblin2Idx = AddThing(&Things, Goblin);

    printf("next empty: %d\n", FindEmpty(&Things));

    RemoveThing(&Things, Goblin2Idx);

    printf("next empty: %d\n", FindEmpty(&Things));

    GetThing(&Things, Goblin2Idx)->Position.x = 2.2;

    printf("player position (%.2f, %.2f)\n",
        GetThing(&Things, PlayerIdx)->Position.x,
        GetThing(&Things, PlayerIdx)->Position.y);

    printf("player generation %d (slot %d)\n", PlayerIdx.Generation,
        PlayerIdx.Idx);

    RemoveThing(&Things, PlayerIdx);
    PlayerIdx = AddThing(&Things, Player);

    printf("player generation %d (slot %d)\n", PlayerIdx.Generation,
        PlayerIdx.Idx);
}
