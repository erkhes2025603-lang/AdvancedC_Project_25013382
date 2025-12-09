#ifndef QUEST_H
#define QUEST_H
#include <stdio.h>
struct player;
typedef enum{ Q_INACTIVE = 0, Q_ACTIVE, Q_COMPLETE, Q_FAILED } quest_status;
typedef enum{ Q_KILL = 0, Q_FETCH, Q_TALK } quest_type;

typedef struct{
    int id;
    char title[80];
    quest_type type;
    char target_name[50];
    int target_count;
    int progress;
    int reward_gold;
    int reward_xp;
    quest_status status;
} quest;

void quests_init(void);
int quests_give_to_player(struct player *p, int quest_id);
void quests_record_kill(struct player *p, const char *enemy_name);
void quests_print_active(const struct player *p);
int quests_claim(struct player *p);
#endif 