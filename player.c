#include <stdio.h>
#include <string.h>
#include "player.h"
void init_player(struct player *p1){
    printf("Enter your name: ");
    scanf("%s", p1->name);
    p1->health = 100;
    p1->damage = 20;
    p1->stamina = 100;
    p1->defense = 0;
    p1->lvl = 1;
    p1->xp = 0;
    p1->xp_to_next_lvl = 50;
    p1->gold = 0;
    //default gear
    strncpy(p1->weapon.name, "Fists", sizeof(p1->weapon.name)-1);
    p1->weapon.damage = 0;
    p1->weapon.type = WEAPON;
    p1->armor.defense = 0;
    strncpy(p1->armor.name, "Clothes", sizeof(p1->armor.name)-1);
    p1->armor.type = ARMOR;
    p1->active_quest.id = 0;
    p1->active_quest.status = Q_INACTIVE;
    p1->active_quest.progress = 0;
    p1->active_quest.target_count = 0;
    p1->active_quest.title[0] = '\0';
    p1->active_quest.target_name[0] = '\0';
}
void show_stats(struct player p1){
    printf("Player name: %s\n", p1.name);
    printf("Level: %d  XP: %d/%d\n", p1.lvl, p1.xp, p1.xp_to_next_lvl);
    printf("HP: %d  Damage: %d  Stamina: %d  Defense: %d\n", p1.health, p1.damage + p1.weapon.damage, p1.stamina, p1.defense + p1.armor.defense);
}

void level_up(struct player *p1) {
    if (!p1) return;
    while (p1->xp >= p1->xp_to_next_lvl) {
        p1->xp -= p1->xp_to_next_lvl;
        p1->lvl += 1;
        p1->xp_to_next_lvl += 50; //cool lvling system
        p1->health += 10;
        p1->damage += 2;
        p1->stamina += 10;
        if(p1->health > 100) p1->health = 100;
        printf(">>> %s reached level %d! HP/DMG/STAMINA increased.\n", p1->name, p1->lvl);
    }
}