#include <stdio.h> 
#include "save.h" 
#include "player.h"
#include "utils.h"

int save_game(struct Player* p, struct World* w, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Ошибка!\n");
        return 0;
    }
    fprintf(file, "%d\n", w->day);
    fprintf(file, "%d\n", w->hour);
    fprintf(file, "%s\n", p->name);
    fprintf(file, "%d\n", p->hp);
    fprintf(file, "%d\n", p->max_hp);
    fprintf(file, "%d\n", p->stamina);
    fprintf(file, "%d\n", p->max_stamina);
    fprintf(file, "%d\n", p->gold);
    fprintf(file, "%d\n", p->attack);
    fprintf(file, "%d\n", p->defense);
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        fprintf(file, "%d\n", p->inventory[i]);
    }
    fprintf(file, "%d\n", p->stats.steps);
    fprintf(file, "%d\n", p->stats.resources_got);
    fprintf(file, "%d\n", p->stats.monsters_killed);
    fprintf(file, "%d\n", p->stats.max_floor);
    fprintf(file, "%d\n", p->stats.max_dealt_dmg);
    fprintf(file, "%d\n", p->stats.best_floor_time);
    fprintf(file, "%d\n", p->stats.total_time);

    fclose(file);
    return 1;
}

