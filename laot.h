#include <stdint.h>
#include <stdio.h>

#define THING_MAX 10000
#define TRUE 1
#define FALSE 0

typedef struct
{
    uint32_t Idx;
    uint32_t Generation;
} thing_ref;

thing_ref
NilThingRef()
{
    return (thing_ref) { 0, 0 };
}

typedef struct
{
    float x;
    float y;
} vec2;

typedef enum {
    Nil,
    Player,
    Monster,
    Ghoul,
    Goblin
} kind;

typedef struct
{
    kind Kind;
    vec2 Position;
    float Health;
} thing;

typedef struct
{
    uint32_t Gen[THING_MAX];
    thing Things[THING_MAX];
    uint8_t Used[THING_MAX];
} things;

uint32_t
Deref(things* Pool, thing_ref Ref)
{
    if (Ref.Idx > 0 && Ref.Idx < THING_MAX && Pool->Used[Ref.Idx]
        && Ref.Generation == Pool->Gen[Ref.Idx]) {
        return Ref.Idx;
    }
    return 0;
}

uint32_t
FindEmpty(things* Pool)
{
    for (int i = 1; i < THING_MAX; i++) {
        if (!Pool->Used[i])
            return i;
    }
    return 0;
}

thing_ref
AddThing(things* Pool, kind Kind)
{
    uint32_t Slot = FindEmpty(Pool);
    if (Slot > 0) {
        printf("AddThing: adding to slot %d\n", Slot);
        Pool->Things[Slot] = (thing) {};
        Pool->Things[Slot].Kind = Kind;
        Pool->Used[Slot] = TRUE;
        Pool->Gen[Slot] += 1;
        return (thing_ref) { Slot, Pool->Gen[Slot] };
    }
    return NilThingRef();
};

void RemoveThing(things* Pool, thing_ref Ref)
{
    Pool->Used[Deref(Pool, Ref)] = FALSE;
}

thing*
GetThing(things* Pool, thing_ref Ref)
{
    return &Pool->Things[Deref(Pool, Ref)];
}
