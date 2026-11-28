#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "weapon.h"

int read_int(const char *prompt, int allow_cancel) {
    int x;
    char buf[100];
    while (1) {
        printf("%s", prompt);
        if (allow_cancel) printf(" (0 - отмена): ");
        if (!fgets(buf, sizeof(buf), stdin)) return 0;
        if (sscanf(buf, "%d", &x) == 1) {
            if (allow_cancel && x == 0) return 0;
            return x;
        }
        printf("Ошибка. Введите число.\n");
    }
}

float read_float(const char *prompt, int allow_cancel) {
    float x;
    char buf[100];
    while (1) {
        printf("%s", prompt);
        if (allow_cancel) printf(" (0 - отмена): ");
        if (!fgets(buf, sizeof(buf), stdin)) return 0;
        if (sscanf(buf, "%f", &x) == 1) {
            if (allow_cancel && x == 0.0f) return 0;
            return x;
        }
        printf("Ошибка. Введите число.\n");
    }
}

void read_string(const char *prompt, char *buf, int size, int allow_cancel) {
    while (1) {
        printf("%s", prompt);
        if (allow_cancel) printf(" (Enter - отмена): ");
        if (fgets(buf, size, stdin)) {
            buf[strcspn(buf, "\n")] = 0;
            if (allow_cancel && strlen(buf) == 0) {
                strcpy(buf, "CANCEL");
                return;
            }
            if (strlen(buf) > 0) return;
        }
    }
}

void load_list(Weapon **head, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) return;
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        if (line[0] == '\n') continue;
        Weapon *n = (Weapon*)malloc(sizeof(Weapon));
        if (!n) break;
        if (sscanf(line, "%63[^|]|%63[^|]|%63[^|]|%d|%d|%f",
                   n->category, n->model, n->caliber,
                   &n->velocity, &n->magazine, &n->weight) == 6) {
            n->next = *head;
            *head = n;
        } else {
            free(n);
        }
    }
    fclose(f);
}

void save_list(Weapon *head, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) return;
    Weapon *c = head;
    while (c) {
        fprintf(f, "%s|%s|%s|%d|%d|%.2f\n", c->category, c->model, c->caliber, c->velocity, c->magazine, c->weight);
        c = c->next;
    }
    fclose(f);
}

void show_list(Weapon *head) {
    if (!head) { printf("Пусто.\n"); return; }
    printf("\n--- Список ---\n");
    int i = 1;
    Weapon *c = head;
    while (c) {
        printf("[%d] %s | %s | %s | %d м/с | %d патр. | %.2f кг\n",
               i++, c->category, c->model, c->caliber, c->velocity, c->magazine, c->weight);
        c = c->next;
    }
}

void add_weapon(Weapon **head) {
    Weapon *n = (Weapon*)malloc(sizeof(Weapon));
    if (!n) return;
    
    read_string("Категория: ", n->category, 64, 1);
    if (strcmp(n->category, "CANCEL") == 0) { free(n); return; }
    
    read_string("Модель: ", n->model, 64, 1);
    if (strcmp(n->model, "CANCEL") == 0) { free(n); return; }
    
    read_string("Калибр: ", n->caliber, 64, 1);
    if (strcmp(n->caliber, "CANCEL") == 0) { free(n); return; }
    
    n->velocity = read_int("Скорость: ", 1);
    if (n->velocity == 0) { free(n); return; }
    
    n->magazine = read_int("Магазин: ", 1);
    if (n->magazine == 0) { free(n); return; }
    
    n->weight = read_float("Масса: ", 1);
    if (n->weight == 0.0f) { free(n); return; }

    n->next = *head;
    *head = n;
    printf("Добавлено.\n");
}

void del_weapon(Weapon **head) {
    show_list(*head);
    int idx = read_int("Номер для удаления", 1);
    if (idx == 0) return;
    
    Weapon *c = *head, *prev = NULL;
    int i = 1;
    while (c && i < idx) { prev = c; c = c->next; i++; }
    
    if (!c) { printf("Неверный номер.\n"); return; }
    if (!prev) *head = c->next;
    else prev->next = c->next;
    
    free(c);
    printf("Удалено.\n");
}

void edit_weapon(Weapon *head) {
    show_list(head);
    int idx = read_int("Номер для редактирования", 1);
    if (idx == 0) return;
    
    Weapon *c = head;
    int i = 1;
    while (c && i < idx) { c = c->next; i++; }
    if (!c) { printf("Неверный номер.\n"); return; }

    char buf[64];
    printf("Категория [%s]: ", c->category);
    fgets(buf, 64, stdin); buf[strcspn(buf, "\n")] = 0;
    if (strlen(buf) > 0) strcpy(c->category, buf);

    printf("Модель [%s]: ", c->model);
    fgets(buf, 64, stdin); buf[strcspn(buf, "\n")] = 0;
    if (strlen(buf) > 0) strcpy(c->model, buf);

    printf("Калибр [%s]: ", c->caliber);
    fgets(buf, 64, stdin); buf[strcspn(buf, "\n")] = 0;
    if (strlen(buf) > 0) strcpy(c->caliber, buf);

    printf("Скорость [%d]: ", c->velocity);
    fgets(buf, 64, stdin); buf[strcspn(buf, "\n")] = 0;
    if (strlen(buf) > 0) sscanf(buf, "%d", &c->velocity);

    printf("Магазин [%d]: ", c->magazine);
    fgets(buf, 64, stdin); buf[strcspn(buf, "\n")] = 0;
    if (strlen(buf) > 0) sscanf(buf, "%d", &c->magazine);

    printf("Масса [%.2f]: ", c->weight);
    fgets(buf, 64, stdin); buf[strcspn(buf, "\n")] = 0;
    if (strlen(buf) > 0) sscanf(buf, "%f", &c->weight);

    printf("Обновлено.\n");
}

void find_weapon(Weapon *head) {
    if (!head) { printf("Пусто.\n"); return; }
    int c = read_int("Поиск (1-категория, 2-модель)", 1);
    if (c == 0) return;

    char key[64];
    printf("Строка: "); fgets(key, 64, stdin); key[strcspn(key, "\n")] = 0;

    int found = 0, i = 1;
    Weapon *cur = head;
    while (cur) {
        if ((c == 1 && strstr(cur->category, key)) || (c == 2 && strstr(cur->model, key))) {
            printf("[%d] %s | %s\n", i, cur->category, cur->model);
            found++;
        }
        cur = cur->next;
        i++;
    }
    if (!found) printf("Не найдено.\n");
}

void free_list(Weapon **head) {
    Weapon *c = *head;
    while (c) {
        Weapon *n = c->next;
        free(c);
        c = n;
    }
    *head = NULL;
}
