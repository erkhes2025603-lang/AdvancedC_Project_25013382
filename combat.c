#include <stdio.h>
#include <stdlib.h>
#include "combat.h"
#include <time.h>
#include "player.h"
#include "items.h"
#include "quest.h"
void combat(struct player *p1, struct enemy mobs[], int mob_count, inventory *inv){
    if(!p1 || !mobs || mob_count <= 0 || !inv)
    return;
struct enemy e = mobs[rand() % mob_count];
    printf("\nYOU'VE ENCOUNTERED AN ENEMY\n");
    printf("Enemy: %s     Health: %d     Damage: %d\n", e.name, e.health, e.damage);

    while(p1->health > 0 && e.health > 0){
        printf("\n1) Attack\n2) Block\n3) Use consumable\n4) Run\n5) Show stats\n> ");
        int fight_choice;

        if(scanf("%d", &fight_choice) != 1){
            while(getchar() != '\n');
            continue;
        }
        if(fight_choice == 1){
     int damage = p1->damage + p1->weapon.damage;
          e.health -= damage;
            printf("You attacked with your %s dealing %d damage!\n", p1->weapon.name, damage);
        }else if (fight_choice == 2){
            int blocked = (e.damage / 2) - p1->armor.defense;
            if(blocked < 0) blocked = 0;
            printf("You blocked receiving %d damage!\n", blocked);
            p1->health -= blocked;
            if(p1->health <= 0) { printf("YOU DIED\n"); return; }
            continue;
        }else if(fight_choice == 3){
            int found = 0;
            for(int i = 0; i < inv->count; ++i){
                if(inv->items[i].type == CONSUMABLES){
                 use_item(p1, &inv->items[i]);
                remove_item(inv, i);
                found = 1;
                    break;
                }
            }
            if(!found) printf("You have no consumables!\n");
            continue;
        }else if(fight_choice == 4){
            if(rand() % 2 == 0){
                printf("You got scared and ran away!\n");
                return;
            }else{
                printf("Failed to escape\n");
            }
        }else if(fight_choice == 5){
            show_stats(*p1);
            continue;
        }else{
            printf("Invalid choice.\n");
            continue;
        }

        // enemy attacks if still alive //
        if(e.health > 0){
            int incoming = e.damage - p1->armor.defense;
            if (incoming < 0) incoming = 0;
            p1->health -= incoming;
            printf("%s attacks you dealing %d damage!\n", e.name, incoming);
            printf("You have %d health\n", p1->health);
        }
    if (p1->health <= 0) {
        printf("YOU DIED\n");
      return;
        }
    }
    if(p1->health > 0 && e.health <= 0){
        printf("YOU DEFEATED %s!\n", e.name);
        int xp_gain = (-e.health) / 2 + 20;
        int gold_gain = (rand() % 10) + 5;
        p1->xp += xp_gain;
        p1->gold += gold_gain;
        printf("XP gained = %d, Gold gained = %d\n", xp_gain, gold_gain);
        if(p1->xp >= p1->xp_to_next_lvl) level_up(p1);
        quests_record_kill(p1, e.name);
        if(rand() % 3 == 0){
            item loot = {"Health Potion", 20, CONSUMABLES, 0, 0};
            printf("The enemy dropped a Health Potion!\n");
            add_item(inv, loot);
        }
    }
}