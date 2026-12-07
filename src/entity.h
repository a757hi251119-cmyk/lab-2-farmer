#ifndef ENTITY_H
#define ENTITY_H
struct Map;
struct Player;

enum EntityType {
    ENT_TREE,
    ENT_HEAL,
    ENT_ROCK,
    ENT_MONSTER
};


struct Entity {
    enum EntityType type;
    char symbol;         
    int x, y;            
    int hp, max_hp;      
    int attack;          
    int drop_item_id;    
    int is_alive;
    int defense;
};

void generate_entities(struct Map* m, int floor_depth);
void interact_with_entity(struct Player* p, struct Entity* e, struct Map* m, char* last_event);
void draw_entities(struct Map* m);
void free_entities(struct Map* m);

#endif