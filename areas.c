#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "areas.h"
#include "combat.h"
#include "npc.h"
#include "items.h"
void explore(struct player *p, struct enemy mobs[], int mob_count, inventory *inv){
    if(!p || !mobs || mob_count <= 0 || !inv)
    return;
    int roll = rand() % 100;
    if(roll < 50){
        printf("You explore and run into enemies!\n");
        combat(p, mobs, mob_count, inv);
    } else if(roll < 70){
        item loot = {"Found Potion", 20, CONSUMABLES, 0, 0};
        printf("You searched the area and found a potion!\n");
        add_item(inv, loot);
    }else if(roll < 85){
        printf("You met someone while exploring...\n");
        npc_interact(p);
    } else{
        printf("You explore for a while but find nothing of interest.\n");
    }
}