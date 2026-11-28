#ifndef WEAPON_H
#define WEAPON_H

typedef struct Weapon {
    char category[64];
    char model[64];
    char caliber[64];
    int  velocity;
    int  magazine;
    float weight;
    struct Weapon *next;
} Weapon;

void load_list(Weapon **head, const char *filename);
void save_list(Weapon *head, const char *filename);
void show_list(Weapon *head);
void add_weapon(Weapon **head);
void del_weapon(Weapon **head);
void edit_weapon(Weapon *head);
void find_weapon(Weapon *head);
void free_list(Weapon **head);

int read_int(const char *prompt, int allow_cancel);
float read_float(const char *prompt, int allow_cancel);
void read_string(const char *prompt, char *buf, int size, int allow_cancel);

#endif
