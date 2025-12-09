#ifndef ITEMS_H
#define ITEMS_H
#define MAX_ITEMS 100
typedef enum{
    WEAPON, ARMOR, CONSUMABLES, VALUABLES
} item_type;
typedef struct{
    char name[50];
    int value;       //sellible items
    item_type type;   //weapons,armors,etc....
    int damage;       //weapons
    int defense;      //armor
} item;
typedef struct{
    item items[MAX_ITEMS];
    int count;
} inventory;
struct player;

void initialize_inventory(inventory *inv);
void add_item(inventory *inv, item new_item);
int remove_item(inventory *inv, int index);
int print_inventory(const inventory *inv);
void use_item(struct player *p, item *it);
#endif