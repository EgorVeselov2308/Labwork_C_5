#include <stdio.h>
#include <stdlib.h>
#include "weapon.h"

void remove_newline(char *buf) {
    int i = 0;
    while (buf[i] != '\0') {
        if (buf[i] == '\n') {
            buf[i] = '\0';
            return;
        }
        i++;
    }
}

int is_cancel(char *buf) {
    char word[] = "отмена";
    int i = 0;
    while (buf[i] != '\0' && word[i] != '\0') {
        if (buf[i] != word[i]) return 0;
        i++;
    }
    return (buf[i] == '\0' && word[i] == '\0');
}

void copy_string(char *dest, char *src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

int contains(char *text, char *key) {
    int i, j;
    if (key[0] == '\0') return 1;
    for (i = 0; text[i] != '\0'; i++) {
        for (j = 0; key[j] != '\0' && text[i+j] == key[j]; j++);
        if (key[j] == '\0') return 1;
    }
    return 0;
}

int read_string(const char *prompt, char *buf, int size) {
    if (prompt[0] != '\0') printf("%s", prompt);
    printf(" (введите 'отмена' для выхода): ");
    fgets(buf, size, stdin);
    remove_newline(buf);
    
    if (is_cancel(buf)) return 1;
    return 0;
}

void load_list(Weapon **head, const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) return;
    char line[256];
    while (fgets(line, sizeof(line), f)) {
        Weapon *n = (Weapon*)malloc(sizeof(Weapon));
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
    int i = 1;
    Weapon *c = head;
    while (c) {
        printf("[%d] %s | %s | %s | %d м/с | %d патр. | %.2f кг\n",
               i++, c->category, c->model, c->caliber, c->velocity, c->magazine, c->weight);
        c = c->next;
    }
    if (i == 1) printf("Пусто.\n");
}

void add_weapon(Weapon **head) {
    Weapon *n = (Weapon*)malloc(sizeof(Weapon));
    
    if (read_string("Категория: ", n->category, 64)) { free(n); printf("Отменено.\n"); return; }
    if (read_string("Модель: ", n->model, 64))       { free(n); printf("Отменено.\n"); return; }
    if (read_string("Калибр: ", n->caliber, 64))     { free(n); printf("Отменено.\n"); return; }

    printf("Скорость: "); scanf("%d", &n->velocity);
    printf("Магазин: ");  scanf("%d", &n->magazine);
    printf("Масса: ");    scanf("%f", &n->weight);
    
    n->next = *head;
    *head = n;
    printf("Добавлено.\n");
}

void del_weapon(Weapon **head) {
    show_list(*head);
    int idx;
    printf("Номер для удаления: "); scanf("%d", &idx);
    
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
    int idx;
    printf("Номер для редактирования: "); scanf("%d", &idx);
    
    while(getchar() != '\n');

    Weapon *c = head;
    int i = 1;
    while (c && i < idx) { c = c->next; i++; }
    if (!c) { printf("Неверный номер.\n"); return; }

    char buf[64];
    
    printf("Категория [%s]: ", c->category);
    if (read_string("", buf, 64)) { printf("Отменено.\n"); return; }
    if (buf[0] != '\0') copy_string(c->category, buf);

    printf("Модель [%s]: ", c->model);
    if (read_string("", buf, 64)) { printf("Отменено.\n"); return; }
    if (buf[0] != '\0') copy_string(c->model, buf);

    printf("Калибр [%s]: ", c->caliber);
    if (read_string("", buf, 64)) { printf("Отменено.\n"); return; }
    if (buf[0] != '\0') copy_string(c->caliber, buf);

    printf("Скорость [%d]: ", c->velocity);
    fgets(buf, 64, stdin); remove_newline(buf);
    if (is_cancel(buf)) { printf("Отменено.\n"); return; }
    if (buf[0] != '\0') sscanf(buf, "%d", &c->velocity);

    printf("Магазин [%d]: ", c->magazine);
    fgets(buf, 64, stdin); remove_newline(buf);
    if (is_cancel(buf)) { printf("Отменено.\n"); return; }
    if (buf[0] != '\0') sscanf(buf, "%d", &c->magazine);

    printf("Масса [%.2f]: ", c->weight);
    fgets(buf, 64, stdin); remove_newline(buf);
    if (is_cancel(buf)) { printf("Отменено.\n"); return; }
    if (buf[0] != '\0') sscanf(buf, "%f", &c->weight);

    printf("Обновлено.\n");
}

void find_weapon(Weapon *head) {
    char key[64];
    printf("1-Категория, 2-Модель: ");
    int c; scanf("%d", &c);
    
    printf("Строка: "); scanf("%63s", key);

    int found = 0, i = 1;
    Weapon *cur = head;
    while (cur) {
        if ((c == 1 && contains(cur->category, key)) || (c == 2 && contains(cur->model, key))) {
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
