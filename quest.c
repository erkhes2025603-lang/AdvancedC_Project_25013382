#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "quest.h"
#include "player.h"
static quest QUEST_DB[] = {
    {1, "Bandit Problem", Q_KILL, "Bandit", 3, 0, 50, 40, Q_INACTIVE},
    {2, "Slime Cleanup", Q_KILL, "Slime", 5, 0, 30, 25, Q_INACTIVE},
    {3, "Lost Necklace", Q_FETCH, "Necklace", 1, 0, 20, 15, Q_INACTIVE}
};
static int QUEST_DB_COUNT = sizeof(QUEST_DB) / sizeof(QUEST_DB[0]);

void quests_init(void){
    for (int i = 0; i < QUEST_DB_COUNT; ++i){
        QUEST_DB[i].progress = 0;
        QUEST_DB[i].status = Q_INACTIVE;
    }
}

int quests_give_to_player(struct player *p, int quest_id){
    if(!p) return 0;
    if(p->active_quest.status == Q_ACTIVE){
        printf("You already have an active quest: %s\n", p->active_quest.title);
        return 0;
    }
    for(int i = 0; i < QUEST_DB_COUNT; ++i){
        if (QUEST_DB[i].id == quest_id) {
            p->active_quest = QUEST_DB[i];
            p->active_quest.progress = 0;
            p->active_quest.status = Q_ACTIVE;
            printf("\nNew quest accepted: %s\n", p->active_quest.title);
            if(p->active_quest.type == Q_KILL){
                printf("Objective: Defeat %d x %s\n", p->active_quest.target_count, p->active_quest.target_name);
            } else if(p->active_quest.type == Q_FETCH){
                printf("Objective: Find and return: %s\n", p->active_quest.target_name);
            }
            return 1;
        }
    }
    printf("Quest id %d not found.\n", quest_id);
    return 0;
}
void quests_record_kill(struct player *p, const char *enemy_name) {
    if (!p || !enemy_name) return;
    if (p->active_quest.status != Q_ACTIVE) return;
    if (p->active_quest.type != Q_KILL) return;
    if (strncmp(p->active_quest.target_name, enemy_name, sizeof(p->active_quest.target_name)) == 0) {
        p->active_quest.progress += 1;
        printf("Quest progress: %s (%d/%d)\n", p->active_quest.title, p->active_quest.progress, p->active_quest.target_count);
        if (p->active_quest.progress >= p->active_quest.target_count) {
            p->active_quest.status = Q_COMPLETE;
            p->gold += p->active_quest.reward_gold;
            p->xp += p->active_quest.reward_xp;
            printf("Quest complete! You received %d gold and %d XP (auto-awarded).\n",
                   p->active_quest.reward_gold, p->active_quest.reward_xp);
        }
    }
}

void quests_print_active(const struct player *p) {
    if (!p) return;
    if (p->active_quest.status == Q_INACTIVE) {
        printf("You have no active quests.\n");
        return;
    }
    printf("\n--- Active Quest ---\n");
    printf("Title: %s\n", p->active_quest.title);
    if (p->active_quest.type == Q_KILL) {
        printf("Type: Kill %s (%d/%d)\n", p->active_quest.target_name, p->active_quest.progress, p->active_quest.target_count);
    } else if (p->active_quest.type == Q_FETCH) {
        printf("Type: Fetch: %s (progress %d/%d)\n", p->active_quest.target_name, p->active_quest.progress, p->active_quest.target_count);
    }
    printf("Status: %d\n", p->active_quest.status);
    printf("--------------------\n");
}

int quests_claim(struct player *p) {
    if (!p) return 0;
    if (p->active_quest.status != Q_COMPLETE) {
        printf("You have no completed quest to claim.\n");
        return 0;
    }
    printf("You formally turn in '%s'. The quest is now cleared.\n", p->active_quest.title);
    p->active_quest.id = 0;
    p->active_quest.status = Q_INACTIVE;
    p->active_quest.progress = 0;
    p->active_quest.target_count = 0;
    p->active_quest.title[0] = '\0';
    p->active_quest.target_name[0] = '\0';
    return 1;
}