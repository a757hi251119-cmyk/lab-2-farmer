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
    fprintf(file, "%d\n", p->stats.max_got_dmg);
    fprintf(file, "%d\n", p->stats.best_floor_time);
    fprintf(file, "%d\n", p->stats.total_time);

    fclose(file);
    return 1;
}


int load_game(struct Player* p, struct World* w, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Ошибка!\n");
        return 0;
    }

    fscanf(file, "%d", &w->day);
    fscanf(file, "%d", &w->hour);
    fscanf(file, "%s", p->name);
    fscanf(file, "%d", &p->hp);
    fscanf(file, "%d", &p->max_hp);
    fscanf(file, "%d", &p->stamina);
    fscanf(file, "%d", &p->max_stamina);
    fscanf(file, "%d", &p->gold);
    fscanf(file, "%d", &p->attack);
    fscanf(file, "%d", &p->defense);
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        fscanf(file, "%d", &p->inventory[i]);
    }
    fscanf(file, "%d", &p->stats.steps);
    fscanf(file, "%d", &p->stats.resources_got);
    fscanf(file, "%d", &p->stats.monsters_killed);
    fscanf(file, "%d", &p->stats.max_floor);
    fscanf(file, "%d", &p->stats.max_dealt_dmg);
    fscanf(file, "%d", &p->stats.max_got_dmg);
    fscanf(file, "%d", &p->stats.best_floor_time);
    fscanf(file, "%d", &p->stats.total_time);

    fclose(file);
    return 1;

}
void backup_save(const char* old, const char* new) {
    FILE* file_read = fopen(old, "r");
    if (file_read == NULL) return; 

    FILE* file_write = fopen(new, "w");
    if (file_write == NULL) {
        fclose(file_read);
        return;
    }

    int ch;
    while ((ch = fgetc(file_read)) != EOF) {
        fputc(ch, file_write);
    }

    fclose(file_read);
    fclose(file_write);
    printf("Резервная копия создана: %s\n", new);
}