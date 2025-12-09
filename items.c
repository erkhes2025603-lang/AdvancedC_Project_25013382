#include <stdio.h>
#include <string.h>
#include "items.h"
#include "player.h"
void initialize_inventory(inventory *inv){
    inv->count = 0;
}
    void add_item(inventory *inv, item new_item){
    if (inv->count >= MAX_ITEMS) {
        printf("Inventory is full! Cannot add %s.\n", new_item.name);
        return;
    }
    inv->items[inv->count] = new_item;
         inv->count++;
}
int remove_item(inventory *inv, int index){
    if(index < 0 || index >= inv->count){
        printf("Invalid index.\n");
        return 0;
    }
    for(int i = index; i < inv->count - 1; i++){
        inv->items[i] = inv->items[i + 1];
    }
    inv->count--;
    return 1;
}
int print_inventory(const inventory *inv){
    if(inv->count == 0){
        printf("Inventory is empty.\n");
        return 0;
    }
printf("----- INVENTORY -----\n");
    for(int i = 0; i < inv->count; i++){
        const item *it = &inv->items[i];
    printf("%d) %s | ", i, it->name);
    switch(it->type){
            case WEAPON:
                printf("WEAPON | Damage: %d\n", it->damage);
                break; 
                case ARMOR:
                printf("ARMOR | Defense: %d\n", it->defense);
                break;
                case CONSUMABLES:
                printf("CONSUMABLE | Value: %d\n", it->value);
                break;
                case VALUABLES:
                printf("VALUABLE | Value: %d\n", it->value);
                break;          
    }
}
    printf("---------------------\n");
    return 1;
}
void use_item(struct player *p, item *it){
    if(it->type != CONSUMABLES){
        printf("%s is not a consumable.\n", it->name);
        return;
    }
    int heal = it->value > 0 ? it->value : 20;
    p->health += heal;
    if(p->health > 100) p->health = 100;
    printf("You used %s and recovered %d HP. Current HP: %d\n", it->name, heal, p->health);
}

