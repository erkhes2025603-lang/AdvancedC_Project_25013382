#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "npc.h"
#include "quest.h"
#include "player.h"
#include "input.h"

void npc_interact(struct player *p){
    if (!p) return;

    const char *names[] ={
        "Jawad Tanweer",
        "Steve Jobless",
        "Elon Husk",
        "Jeff Pesos",
        "Tim Crook",
        "Adolf Rizzler"
    };
    const int npc_count = sizeof(names) / sizeof(names[0]); //choose random npc
    int idx = rand() % npc_count;
    const char *npc_name = names[idx];

    printf("\nYou meet %s.\n", npc_name);
    if(p->active_quest.status == Q_COMPLETE){    
        printf("%s: I see you've completed '%s'. Turn it in now?\n",
               npc_name, p->active_quest.title);
        int choice = 0;
        if(!read_int("1) Turn in quest  2) Not yet\n> ", 1, 2, &choice)){
            printf("Input failed. Returning to main menu.\n");
            return;
        }
        if(choice == 1){
            if(quests_claim(p)){
                printf("%s: Thank you! You're a real hero.\n", npc_name);
            } else{
                printf("%s: Hmm, I couldn't accept your quest.\n", npc_name);
            }
        } else{
            printf("%s: Come back when you're ready.\n", npc_name);
        }
        return;
    }

    printf("%s: Hello traveler. It's dangerous out there.\n", npc_name);

    int offered_quest = 1;   //links npc to a quest
    switch (idx){
        case 2: offered_quest = 2; break;
        case 3: offered_quest = 3; break;
        default: offered_quest = 1; break;
    }

    printf("%s: I could use some help. Will you hear me out?\n", npc_name);
    printf("1) Sure i'll help\n");
    printf("2) No, I'm busy, do it yourself loser\n");
    printf("3) What's my current quest?\n");
    int choice = 0;
    if(!read_int("> ", 1, 3, &choice)){
        printf("Input failed. Returning to main menu.\n");
        return;
    }
    if (choice == 2){
        printf("%s: Ah, suit yourself. Safe travels.\n", npc_name);
        return;
    }

    if(choice == 3){
        quests_print_active(p);
        return;
    }
    if(offered_quest == 1){
        printf("%s: Bandits have been stealing supplies near the old bridge.\n", npc_name);
        printf("Defeat a few bandits and I'll reward you.\n");
    } else if(offered_quest == 2){
        printf("%s: Slimes are everywhere. They are disgusting.\n", npc_name);
    } else if(offered_quest == 3){
        printf("%s: I lost my GPU card. Please find it.\n", npc_name);
    } else{
        printf("%s: There's trouble nearby. Please help if you want.\n", npc_name);
    }
    printf("\nDo you accept this quest?\n");
    printf("1) Accept\n");
    printf("2) Decline\n");

    if(!read_int("> ", 1, 2, &choice)){
        printf("Input failed. Returning to main menu.\n");
        return;
    }

    if (choice == 1){
        if(quests_give_to_player(p, offered_quest)){
            printf("%s: Thank you! Come back when it's done.\n", npc_name);
        } else{
            printf("%s: It seems you can't take that right now.\n", npc_name);
        }
    } else{
        printf("%s: I understand. Be careful out there.\n", npc_name);
    }
}