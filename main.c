#include <stdio.h>
#include "weapon.h"

int main() {
    Weapon *head = NULL;  // указатель на первый элемент списка(изначально пуст)
    load_list(&head, "weapons.txt") // загружаем данные из файла

    int c;  // переменная для выбора пункта меню
    do {
        printf("\n1.Показать 2.Добавить 3.Удалить 4.Редактировать 5.Поиск 0.Выход\n> ");
        scanf("%d", &c);  // читаем номер пункта
        
        while (getchar() != '\n');  // очищаем буфер ввода от остатка строки
        
        if (c == 1) show_list(head);
        else if (c == 2) add_weapon(&head);
        else if (c == 3) del_weapon(&head);
        else if (c == 4) edit_weapon(head);
        else if (c == 5) find_weapon(head);
        
    } while (c != 0);

    save_list(head, "weapons.txt"); // сохраняем список в файл перед выходом
    free_list(&head); // освобождаем всю выделенную память
    return 0;
}
