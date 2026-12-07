#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "player.h"
#include "map.h"
#include "utils.h"


void generate_map(struct Map *m, struct Player *p, int bonus_heal) {
    m->height = rand() % (MAX_MAP_SIZE - MIN_MAP_SIZE + 1) + MIN_MAP_SIZE;
    m->width = rand() % (MAX_MAP_SIZE - MIN_MAP_SIZE + 1) + MIN_MAP_SIZE;
    m->may_destroy = 0;
    m->destroyed = 0;
    m->map = (char**)safe_malloc(m->height * sizeof(char*));
    for (int i = 0; i < m->height; i++) {
        m->map[i] = (char*)safe_malloc(m->width * sizeof(char));
    }
    for (int i = 0; i < m->height; i++) {
        for (int j = 0; j < m->width; j++) {
            m->map[i][j] = EMPTY;
        }
    }
    while (true) {
        p->x = rand() % m->width;
        p->y = rand() % m->height;
        if (m->map[p->y][p->x] == EMPTY) {
            m->map[p->y][p->x] = HERO;
            break;
        }
    }

    m->entity_count = m->width * m->height * ENTITY_PERCENT / 100;
    m->entities = safe_malloc(m->entity_count * sizeof(struct Entity));
    for (int i = 0; i < m->entity_count; i++) {
        while (true) {
            int x = rand() % m->width;
            int y = rand() % m->height;
            int is_busy = 0;

            for (int j = 0; j < i; j++) {
                if (m->entities[j].x == x && m->entities[j].y == y) {
                    is_busy = 1;
                    break;
                }
            }
            if (m->map[y][x] != EMPTY) {
                is_busy = 1;
            }
            if (!is_busy) {
                m->entities[i].x = x;
                m->entities[i].y = y;

                int chance = rand() % 100;
                m->entities[i].is_alive = 1;
                
                if (chance < 50) {
                    m->entities[i].type = ENT_TREE;
                    m->entities[i].symbol = 'T';
                    m->entities[i].hp = 10 + (m->floor * CONST_MN);
                    m->entities[i].max_hp = 10 + (m->floor * CONST_MN);
                    m->entities[i].attack = 0;
                    m->entities[i].drop_item_id = 1;
                    m->entities[i].defense = 0;
                    m->may_destroy += 1;
                }
                else if (chance < 70) {
                    m->entities[i].type = ENT_ROCK;
                    m->entities[i].symbol = 'R';
                    m->entities[i].hp = 20 + (m->floor * CONST_MN);
                    m->entities[i].max_hp = 20 + (m->floor * CONST_MN);
                    m->entities[i].attack = 0;
                    m->entities[i].drop_item_id = 2;
                    m->entities[i].defense = 0;
                    m->may_destroy += 1;
                }
                else if (chance < 90) {
                    if (bonus_heal == 1 && chance >= 80) {
                        m->entities[i].type = ENT_HEAL;
                        m->entities[i].symbol = '+';
                        m->entities[i].hp = 1;
                        m->entities[i].max_hp = 1;
                        m->entities[i].attack = 0;
                        m->entities[i].drop_item_id = 0;
                        m->entities[i].defense = 0;                 
                    }
                    else {
                        m->entities[i].type = ENT_MONSTER;
                        m->entities[i].symbol = 'M';
                        m->entities[i].hp = 30 + (m->floor * CONST_MN);
                        m->entities[i].max_hp = 30 + (m->floor * CONST_MN);
                        m->entities[i].attack = 5 + m->floor;
                        m->entities[i].drop_item_id = 6;
                        m->entities[i].defense = 1 + m->floor;
                        m->may_destroy += 1;
                    }
                }
                else {
                    m->entities[i].type = ENT_HEAL;
                    m->entities[i].symbol = '+';
                    m->entities[i].hp = 1;
                    m->entities[i].max_hp = 1;
                    m->entities[i].attack = 0;
                    m->entities[i].drop_item_id = 0;
                    m->entities[i].defense = 0;
                }
                break;
            }
            
        }
    }
}

void print_map(struct Map *m) {
    for (int i = 0; i < m->height; i++) {
        for (int j = 0; j < m->width; j++) {
            printf("%c", m->map[i][j]);
        }
        printf("\n");
    }
}
void free_map(struct Map* m) {
    if (m->entities != NULL) {
        printf("Память массива сущностей по адресу %p освобождена\n", (void*)m->entities);
        free(m->entities);
        m->entities = NULL;
        m->entity_count = 0;
    }
    if (m->map != NULL) {
        for (int i = 0; i < m->height; i++) {
            free(m->map[i]);
        }
        free(m->map);
        m->map = NULL;
    }
}