#include <stdio.h>
#include <stdlib.h>
#include "weapon.h"

void remove_newline(char *buf) {    // удаляет \n в конце строки, используется после fgets(fgets добавляет \n, если есть место)
    int i = 0;                      
    while (buf[i] != '\0') {        
        if (buf[i] == '\n') {       
            buf[i] = '\0';          
            return;                 
        }
        i++;                        
    }
}    // buf - строка, в которой нужно найти и удалить символ перевода строки \n, i - индекс текущего символа, используется для посимвольного прохода по строке buf

int is_cancel(char *buf) {          // проверка на отмену, buf - проверяемая строка, i - индекс для посимвольного сравнения
    char word[] = "отмена";         
    int i = 0;                      
    while (buf[i] != '\0' && word[i] != '\0') {  // пока обе строки не кончились
        if (buf[i] != word[i]) return 0;         
        i++;                        
    }
    return (buf[i] == '\0' && word[i] == '\0');
}

void copy_string(char *dest, char *src) {   // используется в edit_weapon чтобы обновить поле если пользоваель ввёл новый текст
    int i = 0;                      // индекс
    while (src[i] != '\0') {        // пока не дошли до конца источника
        dest[i] = src[i];           // копируем очередной символ
        i++;                        
    }
    dest[i] = '\0';                 
} // dest - строка-приёмник(куда копируем), src - строка-источник(откуда копируем), i - индекс для посимвольного копирования

int contains(char *text, char *key) {   // используется в find_weapon, проветряет есть ли подсрока key(то что ввёл пользователь) в строке text
    int i, j;
    if (key[0] == '\0') return 1;   // пустая подстрока всегда есть
    for (i = 0; text[i] != '\0'; i++) {         // перебираем позиции начала в text
        for (j = 0; key[j] != '\0' && text[i+j] == key[j]; j++);  // сравниваем посимвольно
        if (key[j] == '\0') return 1;           // key закончился — полное совпадение
    }
    return 0;                                   
} // text - строка в которой ищем подстроку, key - искомая подсрока, i - индекс начала, j - индекс символа внутри key

int read_string(const char *prompt, char *buf, int size) {  // читает строку с помощью fgets, обрезает и проверяет на отмену
    if (prompt[0] != '\0') printf("%s", prompt);  // печатаем подсказку, если она не пустая
    printf(" (введите 'отмена' для выхода): ");
    fgets(buf, size, stdin);                      // читаем строку(stdin - читать с клавиатуры)
    remove_newline(buf);                          // убираем '\n' в конце
    if (is_cancel(buf)) return 1;                 // если "отмена" — сигнал отмены
    return 0;                                     // иначе нормальный ввод
} // prompt - посказка для пользователя, buf - буфер, куда сохраняется введёная строка, size - максимальный размер буфера buf

void load_list(Weapon **head, const char *filename) { // загружает из файла в список, **head - указатель на указатель на первый элемент, filename - имя файла из которого читаем, f - файловый указатель для чтения
    FILE *f = fopen(filename, "r");     // открываем файл на чтение(r - формат read)
    if (!f) return;                     
    char line[256];                     // буфер для одной строки файла
    while (fgets(line, sizeof(line), f)) {          // читаем файл построчно
        Weapon *n = (Weapon*)malloc(sizeof(Weapon)); // выделяем память под новый узел(n - указатель на новый узел)
        if (sscanf(line, "%63[^|]|%63[^|]|%63[^|]|%d|%d|%f",  // разбираем по формату
                   n->category, n->model, n->caliber,
                   &n->velocity, &n->magazine, &n->weight) == 6) {  // все 6 полей прочитаны
            n->next = *head;            // новый узел указывает на предыдущий первый элемент
            *head = n;                  // новый узел становится первым
        } else {
            free(n);                    //освобождаем память
        }
    }
    fclose(f);                          // закрываем файл
}

void save_list(Weapon *head, const char *filename) {  // проходит по всему списку и записывает каждый элемент в файл(чтобы сохранить изменения)
    FILE *f = fopen(filename, "w");     // открываем файл на запись(w - формат write)
    if (!f) return;                     // не открылся то выходим
    Weapon *c = head;                   // указатель для обхода списка
    while (c) {                         // пока есть элементы
        fprintf(f, "%s|%s|%s|%d|%d|%.2f\n",
                c->category, c->model, c->caliber,
                c->velocity, c->magazine, c->weight);
        c = c->next;                    // переходим к следующему
    }
    fclose(f);                          // закрываем файл
}   // *head - указатель на первый элемент, filename - имя файла, *с - указатель для обхода списка

void show_list(Weapon *head) {    // показать список, *head - указатель на первый элемент, i - счётчик номперов элементов, *с - указатель для обхода списка
    int i = 1;                          // счётчик номеров
    Weapon *c = head;                   // указатель для обхода
    while (c) {                         // пока есть элементы
        printf("[%d] %s | %s | %s | %d м/с | %d патр. | %.2f кг\n",  
               i++, c->category, c->model, c->caliber,
               c->velocity, c->magazine, c->weight);
        c = c->next;                    // следующий элемент
    }
    if (i == 1) printf("Пусто.\n");
}

void add_weapon(Weapon **head) {    // добавить, строковые поля через read_string, числовые через scanf
    Weapon *n = (Weapon*)malloc(sizeof(Weapon));    // память под новый узел
    if (read_string("Категория: ", n->category, 64)) { free(n); printf("Отменено.\n"); return; }  // отмена — освобождаем и выходим
    if (read_string("Модель: ", n->model, 64))       { free(n); printf("Отменено.\n"); return; }
    if (read_string("Калибр: ", n->caliber, 64))     { free(n); printf("Отменено.\n"); return; }
    printf("Скорость: "); scanf("%d", &n->velocity);   // читаем целое число
    printf("Магазин: ");  scanf("%d", &n->magazine);   // читаем целое число
    printf("Масса: ");    scanf("%f", &n->weight);     // читаем вещественное число
    n->next = *head;                    // новый узел указывает на предыдущий первый элемент
    *head = n;                          // новый узел становится первым
    printf("Добавлено.\n");
} // n - указатель на новый узел, который выделяется через malloc и заполняется данными

void del_weapon(Weapon **head) { // удаляет элемент по номеру(идём по списку, запоминая предыдущий узел, чтобы переделать список)
    show_list(*head);                   
    int idx;
    printf("Номер для удаления: "); scanf("%d", &idx);  // читаем номер
    Weapon *c = *head, *prev = NULL;    // c — текущий, prev — предыдущий
    int i = 1;                          // счётчик номера
    while (c && i < idx) { prev = c; c = c->next; i++; }  // идём до нужного номера
    if (!c) { printf("Неверный номер.\n"); return; }      // если нужного номера нет то выходим
    if (!prev) *head = c->next;         // удаляем голову — новой головой становится следующий
    else prev->next = c->next;          // иначе "перепрыгиваем" удаляемый узел
    free(c);                            // освобождаем память удалённого узла
    printf("Удалено.\n");
} // **head - указатель на указатель на первый элемент, idx - номер элемента который нужно удалить, c - указатель на текущий узел при поиске удаляемого элемента, prev - указатель на предыдущий узел

void edit_weapon(Weapon *head) {        // idx - номер элемента для редактирования, с - указатель на найденный узел, i - счётчик номера при поиске узла, buf - временный буфер для ввода нового значения
    show_list(head);
    int idx;
    printf("Номер для редактирования: "); scanf("%d", &idx);  // читаем номер
    while (getchar() != '\n');          // очищаем буфер после scanf, иначе fgets прочитает пустую строку
    Weapon *c = head;                   // указатель для поиска
    int i = 1;                          // счётчик номера
    while (c && i < idx) { c = c->next; i++; }  // ищем узел по номеру
    if (!c) { printf("Неверный номер.\n"); return; }  // если номера нет то выходим
    char buf[64];                       // буфер для нового значения
    printf("Категория [%s]: ", c->category);            // печатаем текущее значение
    if (read_string("", buf, 64)) { printf("Отменено.\n"); return; }  // отмена — выходим
    if (buf[0] != '\0') copy_string(c->category, buf);  // не пусто — копируем новое
    printf("Модель [%s]: ", c->model);                  
    if (read_string("", buf, 64)) { printf("Отменено.\n"); return; }
    if (buf[0] != '\0') copy_string(c->model, buf);
    printf("Калибр [%s]: ", c->caliber);                
    if (read_string("", buf, 64)) { printf("Отменено.\n"); return; }
    if (buf[0] != '\0') copy_string(c->caliber, buf);
    printf("Скорость [%d]: ", c->velocity);             // число: читаем строку, чтобы можно было отменить
    fgets(buf, 64, stdin); remove_newline(buf);         // читаем строку и убираем '\n'
    if (is_cancel(buf)) { printf("Отменено.\n"); return; }  // отмена
    if (buf[0] != '\0') sscanf(buf, "%d", &c->velocity);    // не пусто — структурируем число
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

void find_weapon(Weapon *head) {        // поиск по категоии или модели
    char key[64];                       // буфер для искомой строки
    printf("1-Категория, 2-Модель: ");
    int c; scanf("%d", &c);             
    printf("Строка: "); scanf("%63s", key);
    int found = 0, i = 1;               // found — счётчик найденных, i — номер элемента
    Weapon *cur = head;                 // указатель для обхода
    while (cur) {                       // обход по всему списку
        if ((c == 1 && contains(cur->category, key)) ||
            (c == 2 && contains(cur->model, key))) {
            printf("[%d] %s | %s\n", i, cur->category, cur->model);  // вывод
            found++;                    // увеличиваем счётчик
        }
        cur = cur->next;                // следующий элемент
        i++;                            // следующий номер
    } // key - искомая строка, c - выбор поля для поиска, found - счётчик найденных элементов, i - номер текущего элемента при обходе, сur - указатель для обхода списка
    if (!found) printf("Не найдено.\n");
}


void free_list(Weapon **head) {         // освобождение памяти, с - указатель на текущий освобождвемый узел, n - указатель на следуюший узел
    Weapon *c = *head;                  // начинаем с первого
    while (c) {                         // пока есть элементы
        Weapon *n = c->next;            // сохраняем следующий до free(c)
        free(c);                        // освобождаем текущий узел
        c = n;                          // переходим к следующему
    }
    *head = NULL;                       // обнуляем первый
}
