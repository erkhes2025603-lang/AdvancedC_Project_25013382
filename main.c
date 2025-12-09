#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "player.h"
#include "combat.h"
#include "items.h"
#include "menu.h"
#include "npc.h"
#include "areas.h"
#include "quest.h"
#include "input.h"
int main(void){
    srand((unsigned)time(NULL));
    quests_init();
    int result = menu();
    if(result == 4){
    printf("Goodbye!\n");
    return 0;
}
    srand(time(NULL));
    struct player p1;
    init_player(&p1);
    
    if (p1.lvl <= 0) p1.lvl = 1;
    if (p1.xp_to_next_lvl <= 0) p1.xp_to_next_lvl = 50;
    struct enemy mobs[] = {
     {"Goblin", 40, 5},
     {"Orc", 70, 10}, 
     {"Slime", 10, 5},
     {"Bear", 80, 30},
     {"Dragon", 300, 40}, 
     {"Bandit", 30, 20},
     {"CS Student", 10, 10},
     {"Jawad Tanveer Enraged", 100, 20}
   };
   int mob_count = sizeof(mobs) / sizeof(mobs[0]);
   item sword = {"Iron Sword", 10, WEAPON, 5, 0};
   item shield = {"Wooden Shield", 8, ARMOR, 0, 3};
   item potion = {"Health Potion", 0, CONSUMABLES, 0, 0};
   inventory inv;
     initialize_inventory(&inv);
     add_item(&inv, sword);
     add_item(&inv, shield);
     add_item(&inv, potion);
     print_inventory(&inv);
    p1.weapon = sword;
    p1.armor = shield;
    int running = 1;
    while(running){
        printf("\nMain Menu\n");
        printf("1. Explore\n");
        printf("2. Inventory\n");
        printf("3. Stats\n");
        printf("4. Quit\n");
    int choice;
    if(!read_int("> ", 1, 4, &choice)){
            break;
        }
        switch(choice){
            case 1:
                explore(&p1, mobs, mob_count, &inv);
                break;
            case 2:
                print_inventory(&inv);
                break;
            case 3:
                show_stats(p1);
                break;
            case 4:
                running = 0;
                break;
            default:
                printf("Invalid choice.\n");
        }
    }                             // gcc -std=c11 -Wall -Wextra -O2 @(Get-ChildItem -Name *.c) -o rpg.exe
    printf("Goodbye!\n");         // .\rpg.exe
    return 0;
}