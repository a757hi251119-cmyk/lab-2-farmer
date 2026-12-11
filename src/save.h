#ifndef SAVE_H
#define SAVE_H
struct World;
struct Player;



int save_game(struct Player* p, struct World* w, const char* filename);
int load_game(struct Player* p, struct World* w, const char* filename);
void backup_save(const char* old, const char* new);
#endif