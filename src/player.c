#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "player.h"
#include "utils.h"

void create_player(struct Player** p) {
    if (*p != NULL) {
        printf("Сначала создайте персонажа!\n");
        int ans;
        printf("Хотите пересоздать персонажа? 0 - нет, 1 - да\n");
        scanf("%d", &ans);
        if (ans == 0) {
            return;
        }
        else {
            printf("Память структуры по адресу %p освобождена\n", (void*)*p);
            free(*p);
            *p = NULL;
        }
    }

    *p = (struct Player*)malloc(sizeof(struct Player));
    if (*p == NULL) { 
        printf("Ошибка памяти\n"); 
        return; 
    }
    while (getchar() != '\n');
    printf("Введите имя: ");
    fgets((*p)->name, 32, stdin);
    (*p)->active_relic = 0;
    (*p)->name[strcspn((*p)->name, "\n")] = '\0';
    (*p)->hp = 100;
    (*p)->max_hp = 100;
    (*p)->stamina = 100;
    (*p)->max_stamina = 100;
    (*p)->gold = 0;
    (*p)->attack = 5;
    (*p)->defense = 2;
    (*p)->stats.resources_got = 0;
    (*p)->stats.monsters_killed = 0;
    (*p)->stats.steps = 0;
    (*p)->stats.max_floor = 0;
    (*p)->stats.max_dealt_dmg = 0;
    (*p)->stats.max_got_dmg = 0;
    (*p)->stats.best_floor_time = 999999;
    (*p)->stats.total_time = 0;
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        (*p)->inventory[i] = 0;
    }
}

void update_floor_time(time_t start, time_t end, struct Player* p) {
    double finish = difftime(end, start);
    if ((int)finish < p->stats.best_floor_time) {
        p->stats.best_floor_time = (int)finish;
        printf("Новый рекорд времени прохождения этажа: %d сек!\n", (int)finish);
    }
    p->stats.total_time += (int)finish;
}


void show_player_card(struct Player* p) {
    if (!check_player(p)) return;
    printf("=== Карточка персонажа ===\n");
    printf("Имя: %s\n", p->name);
    printf("HP: %d/%d\n", p->hp, p->max_hp);
    printf("Stamina: %d/%d\n", p->stamina, p->max_stamina);
    printf("Удар: %d\n", p->attack);
    printf("Защита: %d\n", p->defense);
    printf("Золото: %d\n", p->gold);
    printf("Инвентарь:\n");
    
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        if (p->inventory[i] != 0) {
            printf("Слот %d: %d\n", i, p->inventory[i]);
        }
    }
}
void show_inventory(struct Player *p, char item_names[][MAX_NAME_LEN]) {
    if (!check_player(p)) return;
    printf("\n===Инвентарь===\n");
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        printf("Слот %d: [%d] - %s\n", i, p->inventory[i], item_names[p->inventory[i]]);
    }
}

void put_item(struct Player *p, char item_names[][MAX_NAME_LEN]) {
    if (!check_player(p)) return;
    int slot = durak("Куда положить?\n");
    if (slot < 0 || slot >= INVENTORY_SIZE) {
        printf("Нет такого слота\n");
        return;
    }
    int obj = durak("Что положить?\n");
    p->inventory[slot] = obj;
    printf("Добавлено %s", item_names[p->inventory[slot]]);
}
void delete_item(struct Player *p, char item_names[][MAX_NAME_LEN]) {
    if (!check_player(p)) return;
    int slot = durak("Какой слот очистить?\n");
    if (slot < 0 || slot >= INVENTORY_SIZE) {
        printf("Нет такого слота\n");
        return;
    }
    p->inventory[slot] = 0;
    printf("Слот очищен\n");
}
void delate_all_items(struct Player* p, char item_names[][MAX_NAME_LEN]) {
    if (!check_player(p)) return;
    int obj = durak("От какого предмета очистить инвентарь?\n");
    int count_slot = 0;
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        if (p->inventory[i] == obj) {
            p->inventory[i] = 0;
            count_slot++;
        }
    }
    printf("Было очищено %d слотов от %s", count_slot, item_names[obj]);
}
void find_item(struct Player *p, char item_names[][MAX_NAME_LEN]) {
    if (!check_player(p)) return;
    char search_name[32];
    printf("Какой предмет хотите найти?\n");
    scanf("%31s", search_name);
    int found_id = -1;
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        if (strcmp(item_names[i], search_name) == 0) {
            found_id = i;
            break;
        }
    }

    if (found_id == -1) {
        printf("Предмет не найден в каталоге\n");
        return;
    }

    int found_in_inv = 0;
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        if (p->inventory[i] == found_id) {
            printf("Найден в слоте %d\n", i);
            found_in_inv = 1;
        }
    }

    if (found_in_inv == 0) {
        printf("В рюкзаке нет этого предмета\n");
    }
}
void write_diary(struct World *w, struct Player *p, char item_names[][MAX_NAME_LEN], int floor) {
    if (!check_player(p)) return;
    FILE* file = fopen("diary.txt", "a");
    if (file == NULL) {
        printf("Ошибка: не удалось открыть файл!\n");
        return;
    }
    fprintf(file, "=== День %d, Час %d ===\n", w->day, w->hour);
    fprintf(file, "Фермер: %s\n", p->name);
    fprintf(file, "Инвентарь:\n");
    for (int i = 0; i < INVENTORY_SIZE; i++) {
        if (p->inventory[i] != 0) {
            fprintf(file, "Слот %d: %s\n", i, item_names[p->inventory[i]]);
        }
    }
    fprintf(file, "Этаж: %d\n", floor);
    fprintf(file, "Добыто ресурсов: %d\n", p->stats.resources_got);
    fprintf(file, "Побеждено монстров: %d\n", p->stats.monsters_killed);
    fclose(file);
    printf("Дневник обновлён\n");

}

void show_stats(struct Player* p) {
    if (!check_player(p)) return;

    printf("========= СТАТИСТИКА ПЕРСОНАЖА %s =========\n", p->name);
    printf(" Сделано шагов:          %d\n", p->stats.steps);
    printf(" Добыто ресурсов:        %d\n", p->stats.resources_got);
    printf(" Побеждено монстров:     %d\n", p->stats.monsters_killed);
    printf(" Максимальный этаж:      %d\n", p->stats.max_floor);
    printf("----------------------------------------\n");
    printf(" Макс. нанесенный урон:  %d\n", p->stats.max_dealt_dmg);
    printf(" Макс. полученный урон:  %d\n", p->stats.max_got_dmg);
    printf("----------------------------------------\n");
    printf(" Рекорд скорости этажа:  %d сек.\n", p->stats.best_floor_time);
    printf(" Всего времени в игре:   %d сек.\n", p->stats.total_time);
    printf("===========================================\n\n");
}