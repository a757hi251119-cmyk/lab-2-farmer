#include "player.h"
#include "save.h"
#include "utils.h"
#include "map.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char* argv[]) {
    struct Player* pl = NULL;
    struct Map* m = NULL;
    struct World world = { 1, START_HOUR };
    char item_names[MAX_ITEMS][MAX_NAME_LEN];
    int choice;
    srand(time(NULL));
    load_items(item_names);

    if (argc > 1) {
        if (strcmp(argv[1], "--restore") == 0) {
            printf("Восстановление save.txt из save.bak...\n");
            backup_save("save.bak", "save.txt"); // восстанавливаем сейв из бэкапа

            pl = safe_malloc(sizeof(struct Player));
            if (load_game(pl, &world, "save.txt") == 1) {
                printf("Профиль восстановлен и загружен!\n");
            }
            else {
                printf("Ошибка восстановления! Файл save.bak пуст или повреждён.\n");
                free(pl);
                pl = NULL;
            }
        }
        else {
            pl = safe_malloc(sizeof(struct Player));
            if (load_game(pl, &world, argv[1]) == 1) {
                printf("Профиль загружен: %s\n", argv[1]);
            }
            else {
                printf("Ошибка загрузки: %s\n", argv[1]);
                free(pl);
                pl = NULL;
            }
        }
    }

    do {
        printf("\n=== Супер весёлый фермер ===\n");
        printf("[0] Выход\n");
        printf("[1] Создать / пересоздать персонажа\n");
        printf("[2] Карточка персонажа\n");
        printf("[3] Посмотреть на часы\n");
        printf("[4] Промотать время\n");
        printf("[5] Посмотреть инвентарь\n");
        printf("[6] Положить предмет в слот\n");
        printf("[7] Выбросить предмет\n");
        printf("[8] Очистить от мусора\n");
        printf("[9] Найти предмет\n");
        printf("[10] Записать в дневник\n");
        printf("[11] Анализатор логов\n");
        printf("[12] Навстречу приключениям!\n");
        printf("[13] Лечь спать\n");
        printf("[14] Сохранить персонажа\n");
        printf("[15] Загрузить персонажа\n");
        printf("[16] Показать статистику\n");
        printf("Выбор: ");
        while (scanf("%d", &choice) != 1) {
            printf("Ошибка! Введите число: ");
            while (getchar() != '\n');
        }
        switch (choice) {
        case 0:
            printf("Выход\n");
            break;
        case 1:
            create_player(&pl);
            break;
        case 2:
            show_player_card(pl);
            break;
        case 3:
            show_time(&world);
            break;
        case 4:
            if (!check_player(pl)) break;
            change_time(&world);
            break;
        case 5:
            show_inventory(pl, item_names);
            break;
        case 6:
            put_item(pl, item_names);
            break;
        case 7:
            delete_item(pl, item_names);
            break;
        case 8:
            delate_all_items(pl, item_names);
            break;
        case 9:
            find_item(pl, item_names);
            break;
        case 10:
            write_diary(&world, pl, item_names, 0);
            break;
        case 11:
            process_logs();
            break;
        case 12:
            if (!check_player(pl)) break;
            char last_event[128] = "Приключение началось!";
            struct Map map;
            map.floor = 1;
            generate_map(&map, pl, 0);
            char move;
            int wrap_count = 0;
            int portal_spawned = 0;
            int new_x, new_y;
            time_t floor_start_time = time(NULL);
            time_t floor_end_time;


            while (true) {
                const char* relic_name = "Нет";
                if (pl->active_relic == 1) relic_name = "Кольцо жадности";
                if (pl->active_relic == 2) relic_name = "Сапоги-скороходы";
                if (pl->active_relic == 3) relic_name = "Камень тролля";

                printf("HP: %d/%d | Стамина: %d/%d | Золото: %d | Этаж: %d | Время: %02d:00 | Амулет: %s\n",
                    pl->hp, pl->max_hp, pl->stamina, pl->max_stamina, pl->gold, map.floor, world.hour, relic_name);
                printf("| %s |\n", last_event);
                draw_entities(&map);
                print_map(&map);
                printf("Куда идём? (W/A/S/D, Q - выход): ");
                scanf(" %c", &move);
                if (move == 'Q') {
                    floor_end_time = time(NULL);
                    update_floor_time(floor_start_time, floor_end_time, pl);
                    write_diary(&world, pl, item_names, map.floor);
                    save_game(pl, &world, "autosave.txt");
                    printf("Автосохранение выполнено.\n");
                    free_map(&map);
                    break;
                }
                if (move == 'W') {
                    new_x = pl->x;
                    new_y = pl->y - 1;
                }
                if (move == 'A') {
                    new_x = pl->x - 1;
                    new_y = pl->y;
                }
                if (move == 'S') {
                    new_x = pl->x;
                    new_y = pl->y + 1;
                }
                if (move == 'D') {
                    new_x = pl->x + 1;
                    new_y = pl->y;
                }
                if (new_x >= map.width || new_y >= map.height || new_y < 0 || new_x < 0) {
                    wrap_count++;
                }
                new_x = (new_x + map.width) % map.width;
                new_y = (new_y + map.height) % map.height;

                if (wrap_count >= 3 && portal_spawned == 0) {
                    while (true) {
                        int px = rand() % map.width;
                        int py = rand() % map.height;
                        if (map.map[py][px] == EMPTY && px != pl->x && py != pl->y) {
                            map.map[py][px] = PORTAL;
                            portal_spawned = 1;
                            break;
                        }
                    }
                }

                int entity_id = -1;
                for (int i = 0; i < map.entity_count; i++) {
                    if (map.entities[i].is_alive == 1 && map.entities[i].x == new_x && map.entities[i].y == new_y) {
                        entity_id = i;
                        break;
                    }
                }

                if (entity_id != -1) {
                    struct Entity* found_entity = &map.entities[entity_id];
                    interact_with_entity(pl, found_entity, &map, last_event);
                    pl->stamina -= 2;
                    if (found_entity->is_alive == 0) {
                        map.map[found_entity->y][found_entity->x] = EMPTY;
                    }
            
                    if (found_entity->type == ENT_HEAL) {
                        map.map[pl->y][pl->x] = EMPTY;
                        pl->x = new_x;
                        pl->y = new_y;
                        map.map[pl->y][pl->x] = HERO;
                    }
                }
                
                else if (map.map[new_y][new_x] == PORTAL) {
                    floor_end_time = time(NULL);
                    update_floor_time(floor_start_time, floor_end_time, pl);
                    floor_start_time = time(NULL);
                    free_map(&map);
                    map.floor++;
                    if (map.floor > pl->stats.max_floor) {
                        pl->stats.max_floor = map.floor;
                    }
                    int gold_reward = 10 * map.floor;
                    if (pl->active_relic == 1) gold_reward *= 2; // Кольцо жадности
                    pl->gold += gold_reward;
                    world.hour += 1; 
                    if (world.hour >= 24) {
                        world.day++;
                        world.hour %= 24;
                    }

                    int stamina_cost_floor = 5;
                    if (pl->active_relic == 2) stamina_cost_floor = 1; // Сапоги-скороходы
                    pl->stamina -= stamina_cost_floor;

                    if (pl->stamina < 0) {
                        printf("Вы пали без сил! Эвакуация...\n");
                        floor_end_time = time(NULL);
                        update_floor_time(floor_start_time, floor_end_time, pl);
                        write_diary(&world, pl, item_names, map.floor);
                        pl->gold /= 2;
                        free_map(&map);
                        break;
                    }

                    if (pl->hp <= 0) {
                        printf("Вы погибли! Экстренная эвакуация...\n");
                        floor_end_time = time(NULL);
                        update_floor_time(floor_start_time, floor_end_time, pl);
                        write_diary(&world, pl, item_names, map.floor);
                        pl->gold /= 2;
                        free_map(&map);
                        break;
                    }

                    if (rand() % 100 < 20) {
                        int new_relic = rand() % 3 + 1;
                        printf("Вы нашли реликвию! Надеть (1) или продать за 25 золота (2)? ");
                        int choice = durak("");
                        if (choice == 1) {
                            pl->active_relic = new_relic;
                        }
                        else {
                            pl->gold += 25;
                        }
                    }

                    if (map.destroyed < map.may_destroy / 10) {
                        printf("Природа довольна вашей бережностью! На следующем этаже больше аптечек.\n");
                        generate_map(&map, pl, 1);
                    }
                    else {
                        generate_map(&map, pl, 0);
                    }
                    wrap_count = 0;
                    portal_spawned = 0;                   
                }
                else {
                    map.map[pl->y][pl->x] = EMPTY;
                    pl->x = new_x;
                    pl->y = new_y;
                    pl->stats.steps += 1;
                    sprintf(last_event, "Вы идете по карте...");
                    map.map[pl->y][pl->x] = HERO;
                }

                int stamina_cost = 1;
                if (pl->active_relic == 1) stamina_cost = 2; // Кольцо жадности
                pl->stamina -= stamina_cost;

                if (pl->active_relic == 3) { // Камень тролля
                    pl->hp += 1;
                    if (pl->hp > pl->max_hp) pl->hp = pl->max_hp;
                }
                // ЭНТЫ
                if (map.destroyed > map.may_destroy / 2) {
                    for (int i = 0; i < map.entity_count; i++) {
                        if (map.entities[i].is_alive == 0) {
                            int ex, ey; // ПОИСК СЛУЧАЙНОГО МЕСТА
                            while (true) {
                                ex = rand() % map.width;
                                ey = rand() % map.height;
                                if (map.map[ey][ex] == EMPTY) {
                                    break; 
                                }
                            }
                            map.entities[i].x = ex;
                            map.entities[i].y = ey;
                            
                            map.entities[i].is_alive = 1;
                            map.entities[i].type = ENT_MONSTER;
                            map.entities[i].symbol = 'E';
                            map.entities[i].hp = 45 + (map.floor * CONST_MN);
                            map.entities[i].max_hp = 45 + (map.floor * CONST_MN);
                            map.entities[i].attack = 10 + map.floor;
                            map.entities[i].defense = 5 + map.floor;

                            map.destroyed -= map.may_destroy / 2;
                            printf("Природа разгневана! На карте появился Энт!\n");
                            break;
                        }
                    }
                }

                if (pl->stamina < 0 || (world.hour >= 2 && world.hour < 8)) {
                    printf("Вы пали без сил! Эвакуация...\n");
                    floor_end_time = time(NULL);
                    update_floor_time(floor_start_time, floor_end_time, pl);
                    write_diary(&world, pl, item_names, map.floor);
                    pl->gold /= 2;
                    free_map(&map);
                    break;
                }
            }
            break;
        case 13:
            if (!check_player(pl)) break;
            world.day++;
            world.hour = 8;
            pl->hp = pl->max_hp;
            pl->stamina = pl->max_stamina;
            printf("Вы выспались! День %d, 08:00\n", world.day);

            save_game(pl, &world, "autosave.txt");
            printf("Автосохранение выполнено.\n");
            break;
        case 14:
            if (!check_player(pl)) break;
            backup_save("save.txt", "save.bak");
            save_game(pl, &world, "save.txt");
            printf("Прогресс сохранен! Старая версия скопирована в save.bak\n");
            break;
        case 15:
            if (pl != NULL) {
                printf("Удаляем старого игрока...\n");
                free(pl);
                pl = NULL;
            }
            pl = safe_malloc(sizeof(struct Player)); // выделяем память для нового игрока

            if (load_game(pl, &world, "save.txt") == 1) { // загружаем данные из файла
                printf("Загружено!\n");
            }
            else {
                printf("Ошибка загрузки!\n");
                free(pl); // если не загрузилось, очищаем память
                pl = NULL;
            }
            break;
        case 16:
            if (!check_player(pl)) break;
            show_stats(pl);

        default:
            printf("Неверный ввод\n");

        }
    }
        while (choice != 0);
        if (pl != NULL) {
            printf("Память структуры по адресу %p освобождена\n", (void*)pl);
            free(pl);
            pl = NULL;
        }
        return 0;
}
    