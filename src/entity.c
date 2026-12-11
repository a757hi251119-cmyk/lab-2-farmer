#include <stdio.h>
#include <string.h>
#include "player.h"
#include "entity.h"
#include "map.h"

void draw_entities(struct Map* m) {
    for (int i = 0; i < m->entity_count; i++) {
        if (m->entities[i].is_alive == 1) {
            int ex = m->entities[i].x;
            int ey = m->entities[i].y;
            if (m->map[ey][ex] != HERO) {
                m->map[ey][ex] = m->entities[i].symbol;
            }
        }
    }
}

void interact_with_entity(struct Player* p, struct Entity* e, struct Map *m, char* last_event) {
    if (e->is_alive == 0) {
        return;
    }
    p->stamina -= 2;
    if (e->type == ENT_TREE || e->type == ENT_ROCK) {
        e->hp -= p->attack;
        char* name = (e->type == ENT_TREE) ? "дерево" : "камень";
        sprintf(last_event, "Вы ударили %s на %d. Осталось %d HP", name, p->attack, e->hp);

        if (e->hp <= 0) {
            e->is_alive = 0;
            m->destroyed += 1;
            
            int free_slot = -1;
            for (int i = 0; i < INVENTORY_SIZE; i++) {
                if (p->inventory[i] == 0) {
                    free_slot = i;
                    break;
                }
            }
            if (free_slot != -1) {
                p->inventory[free_slot] = e->drop_item_id;
                sprintf(last_event, "Вы разрубили объект и получили объект");
                p->stats.resources_got += 1;
            }
            else {
                sprintf(last_event, "Рюкзак полон");
            }
        }
    }
    else if (e->type == ENT_HEAL) {
        p->hp += 20;
        if (p->hp > p->max_hp) {
            p->hp = p->max_hp;
        }
        e->is_alive = 0;
        sprintf(last_event, "Вы выпили зелье и восстановили 20 HP");
    }
    else if (e->type == ENT_MONSTER) {
        int demage_to_monster = p->attack - (e->defense / 2);
        if (demage_to_monster < 1) {
            demage_to_monster = 1;
        }
        if (demage_to_monster > p->stats.max_dealt_dmg) {
            p->stats.max_dealt_dmg = demage_to_monster;
        }
        e->hp -= demage_to_monster;
        sprintf(last_event, "Вы нанесли монстру %d урона. У монстра осталось %d HP.", demage_to_monster, e->hp);
                
        if (e->hp <= 0) {
            e->is_alive = 0;
            p->gold += 20;
            sprintf(last_event, "Монстр был убит! Вы получили +20 золота");
            p->stats.monsters_killed += 1;
            m->destroyed += 1;
        }
        else {
            int demage_to_hero = e->attack - (p->defense / 2);
            if (demage_to_hero < 1) {
                demage_to_hero = 1;
            }
            if (demage_to_hero > p->stats.max_got_dmg) {
                p->stats.max_got_dmg = demage_to_hero;
            }
            p->hp -= demage_to_hero;
            sprintf(last_event, "Вы нанесли монстру %d/%d урона. Монстр нанес вам %d/%d.", demage_to_monster, e->hp, demage_to_hero, p->hp);
        }
    }
}