#ifndef PLAYER_H
#define PLAYER_H
#include "items.h"
#include "quest.h"
struct player{
    char name[50];
    int health;
    int damage;
    int stamina;
    int defense;
    int lvl;
    int xp;
    int xp_to_next_lvl;
    int gold;
    item weapon;
    item armor;
    quest active_quest;
};
void init_player(struct player *p1);
void show_stats(struct player p1);
void level_up(struct player *p1);

#endif