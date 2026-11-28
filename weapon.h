#ifndef WEAPON_H
#define WEAPON_H

typedef struct {
    char category[64];
    char model[64];
    char caliber[64];
    int  velocity;
    int  magazine;
    float weight;
} Weapon;

extern Weapon *db;
extern int count;

void load(void);
void save(void);
void show(void);
void add(void);
void del(void);
void edit(void);
void find(void);

#endif
