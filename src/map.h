#ifndef MAP_H
#define MAP_H
#define MIN_MAP_SIZE 5
#define MAX_MAP_SIZE 30
#define WALL '#'
#define EMPTY '.'
#define HERO '@'
#define TREE 'T'
#define ROCK 'R'
#define PORTAL 'P'
#define CREATURE_COUNT 5
#define CONST_MN 10
#define ENTITY_PERCENT 15
#include "player.h"
#include "entity.h"

struct Map {
	struct Entity* entities;
	char** map;
	int width;
	int height;
	int floor;
	int entity_count;
	int may_destroy;
	int destroyed;
};
void generate_map(struct Map* m, struct Player* p, int bonus_heal);
void print_map(struct Map* m);
void free_map(struct Map* m);
#endif
