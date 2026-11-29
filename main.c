#include <stdio.h>
#include "weapon.h"

int main() {
    Weapon *head = NULL;
    load_list(&head, "weapons.txt");

    int c;
    do {
        printf("\n1.Показать 2.Добавить 3.Удалить 4.Редактировать 5.Поиск 0.Выход\n> ");
        scanf("%d", &c);
        
        while (getchar() != '\n'); 
        
        if (c == 1) show_list(head);
        else if (c == 2) add_weapon(&head);
        else if (c == 3) del_weapon(&head);
        else if (c == 4) edit_weapon(head);
        else if (c == 5) find_weapon(head);
        
    } while (c != 0);

    save_list(head, "weapons.txt");
    free_list(&head);
    return 0;
}
