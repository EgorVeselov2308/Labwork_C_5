#include <stdio.h>
#include "weapon.h"

int main(void) {
    Weapon *head = NULL;
    load_list(&head, "weapons.txt");

    int c;
    do {
        printf("\n=== МЕНЮ ===\n");
        printf("1.Показать 2.Добавить 3.Удалить 4.Редактировать 5.Поиск 0.Выход\n> ");
        scanf("%d", &c);
        while(getchar() != '\n');

        switch (c) {
            case 1: show_list(head); break;
            case 2: add_weapon(&head); break;
            case 3: del_weapon(&head); break;
            case 4: edit_weapon(head); break;
            case 5: find_weapon(head); break;
            case 0: break;
            default: printf("Нет такого пункта.\n");
        }
    } while (c != 0);

    save_list(head, "weapons.txt");
    free_list(&head);
    return 0;
}
