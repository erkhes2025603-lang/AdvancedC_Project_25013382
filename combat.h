#ifndef COMBAT_H
#define COMBAT_H
#include "player.h"
#include "items.h" 
struct enemy{
    char name[50];
    int health;
    int damage;
};

void combat(struct player *p1, struct enemy mobs[], int mob_count, inventory *inv);
#endif