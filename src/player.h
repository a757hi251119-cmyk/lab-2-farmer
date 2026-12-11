#include <time.h>
#ifndef PLAYER_H
#define PLAYER_H
#define INVENTORY_SIZE 10
#define MAX_NAME_LEN 32


struct World;

struct Stats {
	int steps;
	int resources_got;
	int monsters_killed;
	int max_floor;
	int max_dealt_dmg; // макс нанесенный удар
	int max_got_dmg; // макс полученный удар
	int best_floor_time; // мин время прохождения этажа
	int total_time; // сумарнное время в игре
};

struct Player {
	char name[32];
	int hp, max_hp;
	int stamina, max_stamina;
	int gold;
	int x, y;
	int inventory[INVENTORY_SIZE];
	int active_relic; // 0 - нет, 1 - кольцо Жадности, 2 - сапоги-скороходы, 3 - камень тролля
	int attack, defense;
	struct Stats stats;
};



void create_player(struct Player** p);
void show_player_card(struct Player *p);
void show_inventory(struct Player* p, char item_names[][MAX_NAME_LEN]);
void put_item(struct Player* p, char item_names[][MAX_NAME_LEN]);
void delete_item(struct Player* p, char item_names[][MAX_NAME_LEN]);
void delate_all_items(struct Player* p, char item_names[][MAX_NAME_LEN]);
void find_item(struct Player* p, char item_names[][MAX_NAME_LEN]);
void write_diary(struct World* w, struct Player* p, char item_names[][MAX_NAME_LEN], int floor);
void update_floor_time(time_t start, time_t end, struct Player* p);
void show_stats(struct Player* p);
#endif 