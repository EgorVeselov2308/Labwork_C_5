#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "weapon.h"

Weapon *db = NULL;
int count = 0;

void load(void) {
    FILE *f = fopen("weapons.txt", "r");
    if (!f) return;
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        Weapon w;
        if (sscanf(line, "%63[^|]|%63[^|]|%63[^|]|%d|%d|%f",
                   w.category, w.model, w.caliber,
                   &w.velocity, &w.magazine, &w.weight) == 6) {
            db = realloc(db, (count + 1) * sizeof(Weapon));
            db[count++] = w;
        }
    }
    fclose(f);
}

void save(void) {
    FILE *f = fopen("weapons.txt", "w");
    if (!f) return;
    for (int i = 0; i < count; i++)
        fprintf(f, "%s|%s|%s|%d|%d|%.2f\n",
                db[i].category, db[i].model, db[i].caliber,
                db[i].velocity, db[i].magazine, db[i].weight);
    fclose(f);
}

void show(void) {
    if (count == 0) { printf("Пусто.\n"); return; }
    for (int i = 0; i < count; i++)
        printf("[%d] %s | %s | %s | %d м/с | %d патр. | %.2f кг\n",
               i, db[i].category, db[i].model, db[i].caliber,
               db[i].velocity, db[i].magazine, db[i].weight);
}

void add(void) {
    Weapon w;
    printf("Категория: "); scanf("%63s", w.category);
    printf("Модель: ");    scanf("%63s", w.model);
    printf("Калибр: ");    scanf("%63s", w.caliber);
    printf("Скорость (м/с): "); scanf("%d", &w.velocity);
    printf("Магазин (патр.): "); scanf("%d", &w.magazine);
    printf("Масса (кг): "); scanf("%f", &w.weight);
    db = realloc(db, (count + 1) * sizeof(Weapon));
    db[count++] = w;
    printf("Добавлено.\n");
}

void del(void) {
    show();
    int i;
    printf("Номер для удаления: "); scanf("%d", &i);
    if (i < 0 || i >= count) { printf("Неверно.\n"); return; }
    for (int j = i; j < count - 1; j++) db[j] = db[j + 1];
    count--;
    printf("Удалено.\n");
}

void edit(void) {
    show();
    int i;
    printf("Номер для редактирования: "); scanf("%d", &i);
    if (i < 0 || i >= count) { printf("Неверно.\n"); return; }
    printf("Категория: "); scanf("%63s", db[i].category);
    printf("Модель: ");    scanf("%63s", db[i].model);
    printf("Калибр: ");    scanf("%63s", db[i].caliber);
    printf("Скорость (м/с): "); scanf("%d", &db[i].velocity);
    printf("Магазин (патр.): "); scanf("%d", &db[i].magazine);
    printf("Масса (кг): "); scanf("%f", &db[i].weight);
    printf("Обновлено.\n");
}

void find(void) {
    char key[64];
    printf("1. По категории\n2. По модели\nВыбор: ");
    int c; scanf("%d", &c);
    printf("Строка: "); scanf("%63s", key);
    int found = 0;
    for (int i = 0; i < count; i++) {
        if ((c == 1 && strstr(db[i].category, key)) ||
            (c == 2 && strstr(db[i].model, key))) {
            printf("[%d] %s | %s | %s | %d м/с | %d патр. | %.2f кг\n",
                   i, db[i].category, db[i].model, db[i].caliber,
                   db[i].velocity, db[i].magazine, db[i].weight);
            found++;
        }
    }
    if (!found) printf("Не найдено.\n");
}

int main(void) {
    load();
    int c;
    do {
        printf("\n1.Показать 2.Добавить 3.Удалить 4.Редактировать 5.Поиск 0.Выход\n> ");
        scanf("%d", &c);
        if (c == 1) show();
        else if (c == 2) add();
        else if (c == 3) del();
        else if (c == 4) edit();
        else if (c == 5) find();
        else if (c != 0) printf("Нет пункта.\n");
    } while (c != 0);
    save();
    free(db);
    return 0;
}
