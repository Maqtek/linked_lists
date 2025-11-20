#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

#define IsEmpty(list)                                                    \
    do                                                                   \
    {                                                                    \
        if ((list)->nodes->head == NULL)                                 \
        {                                                                \
            printf("Нельзя выполнить, так как нет р.у. Список пуст.\n"); \
            return;                                                      \
        }                                                                \
    } while (0)

#define CLR_BUFFER                                    \
    do                                                \
    {                                                 \
        int ch;                                       \
        while ((ch = getchar()) != '\n' && ch != EOF) \
        {                                             \
        }                                             \
    } while (0)

typedef struct Node2
{
    char data;
    struct Node2 *next;
    struct Node2 *prev;
} Node2;

typedef struct DoubleLinkedList
{
    Node2 *head;
    Node2 *tail;
} DoubleLinkedList;

typedef struct List
{
    DoubleLinkedList *nodes;
    Node2 *pointer;
    int is_edit;
    int is_empty;
    char taken_el;
    int has_taken_el;
} List;

int Menu(List *);
void StartWork(List *);
void ClearList(List *);
void IsListEmpty(List *);
void SetPointerToStart(List *);
void SetPointerToEnd(List *);
void IsPointerAtStartOrEnd(List *);
void MovePointerLeft(List *);
void MovePointerRight(List *);
void ShowElementBeforePointer(List *);
void ShowElementBehindPointer(List *);
void DeleteElementBeforePointer(List *);
void DeleteElementBehindPointer(List *);
void TakeElementBeforePointer(List *);
void TakeElementBehindPointer(List *);
void ChangeElementBeforePointer(List *);
void ChangeElementBehindPointer(List *);
void AddElementBeforePointer(List *);
void AddElementBehindPointer(List *);
void PrintList(List *);
void EndWork(List *);
void ExitProgramm(List *);

int main(void)
{
    List list = {NULL, NULL, 0, 1, '\0', 0};
    int is_running = 1;

    setlocale(LC_ALL, "Russian");

    list.nodes = malloc(sizeof(DoubleLinkedList));
    list.nodes->head = NULL;
    list.nodes->tail = NULL;
    list.pointer = list.nodes->head;
    list.is_edit = 0;
    list.is_empty = 1;
    list.has_taken_el = 0;

    while (is_running)
        if (!Menu(&list))
            is_running = 0;
}

int Menu(List *list)
{
    int action;

    printf("\n \
[======================-МЕНЮ-=======================]\n \
1. Начать работу со списком\n \
2. Сделать список пустым\n \
3. Список пуст?\n \
4. Установить р.у. в начало списка\n \
5. Установить р.у. в конец списка\n \
6. Р.у.находится в начале списка или в конце?\n \
7. Передвинуть р.у. списка влево\n \
8. Передвинуть р.у. списка вправо\n \
9. Показать значение элемента перед р.у.\n \
10. Показать значение элемента за р.у.\n \
11. Удалить элемент списка перед р.у.\n \
12. Удалить элемент списка за р.у.\n \
13. Взять элемент из списка перед р.у.\n \
14. Взять элемент из списка за р.у.\n \
15. Изменить значение элемента перед р.у.\n \
16. Изменить значение элемента за р.у.\n \
17. Добавить элемент перед р.у.\n \
18. Добавить элемент за р.у.\n \
19. Распечатать список\n \
20. Закончить работу со списком\n \
21. Закончить работу программы\n \
\n\
Выберите действие: ");

    if (!scanf("%d", &action))
    {
        printf("Неверный ввод\n");
        CLR_BUFFER;
        return 1;
    }
    putchar('\n');

    if (list->is_edit == 0)
        switch (action)
        {

        case 1:
            StartWork(list);
            return 1;
        case 21:
            ExitProgramm(list);
            return 0;
        default:
            CLR_BUFFER;
            printf("Начните работу со списком!\n");
            return 1;
        }

    else
        switch (action)
        {

        case 1:
            printf("Работа со списком уже начата!\n");
            return 1;
        case 2:
            ClearList(list);
            return 2;
        case 3:
            IsListEmpty(list);
            return 3;
        case 4:
            SetPointerToStart(list);
            return 4;
        case 5:
            SetPointerToEnd(list);
            return 5;
        case 6:
            IsPointerAtStartOrEnd(list);
            return 6;
        case 7:
            MovePointerLeft(list);
            return 7;
        case 8:
            MovePointerRight(list);
            return 8;
        case 9:
            ShowElementBeforePointer(list);
            return 9;
        case 10:
            ShowElementBehindPointer(list);
            return 10;
        case 11:
            DeleteElementBeforePointer(list);
            return 11;
        case 12:
            DeleteElementBehindPointer(list);
            return 12;
        case 13:
            TakeElementBeforePointer(list);
            return 13;
        case 14:
            TakeElementBehindPointer(list);
            return 14;
        case 15:
            ChangeElementBeforePointer(list);
            return 15;
        case 16:
            ChangeElementBehindPointer(list);
            return 16;
        case 17:
            AddElementBeforePointer(list);
            return 17;
        case 18:
            AddElementBehindPointer(list);
            return 18;
        case 19:
            PrintList(list);
            return 19;
        case 20:
            EndWork(list);
            return 20;
        case 21:
            ExitProgramm(list);
            return 0;
        default:
            CLR_BUFFER;
            printf("Такого действия не сущетсвует! Введите корректное.\n");
            return 1;
        }
}
void StartWork(List *list)
{
    list->is_edit = 1;
    printf("Работа со списком начата.\n");
}

void ClearList(List *list)
{
    Node2 *cur = list->nodes->head;

    while (cur != NULL)
    {
        Node2 *next = cur->next;
        free(cur);
        cur = next;
    }
    list->nodes->head = list->nodes->tail = NULL;
    list->is_empty = 1;
    printf("Список очищен.\n");
}

void IsListEmpty(List *list)
{
    if (list->is_empty)
        printf("Список пуст.\n");
    else
        printf("Список не пуст.\n");
}

void SetPointerToStart(List *list)
{
    IsEmpty(list);
    list->pointer = list->nodes->head;
    PrintList(list);
}

void SetPointerToEnd(List *list)
{
    IsEmpty(list);
    list->pointer = list->nodes->tail;
    PrintList(list);
}

void IsPointerAtStartOrEnd(List *list)
{

    IsEmpty(list);
    if (list->pointer == list->nodes->head)
        printf("Рабочий указатель в начале списка.\n");
    else if (list->pointer == list->nodes->tail)
        printf("Рабочий указатель в конце списка.\n");
    else
        printf("Указатель ни в начале, ни в конце списка.\n");
    PrintList(list);
}

void MovePointerLeft(List *list)
{
    IsEmpty(list);
    if (list->pointer == list->nodes->head)
    {
        printf("Нельзя выполнить, так как р. у. находится в начале списка!\n");
    }
    else
        list->pointer = list->pointer->prev;
    PrintList(list);
}

void MovePointerRight(List *list)
{
    IsEmpty(list);
    if (list->pointer == list->nodes->tail)
    {
        printf("Нельзя выполнить, так как р. у. находится в конце списка!\n");
    }
    else
        list->pointer = list->pointer->next;
    PrintList(list);
}

void ShowElementBeforePointer(List *list)
{
    IsEmpty(list);
    if (list->pointer == list->nodes->head)
    {
        printf("Нельзя выполнить, так как р. у. находится в начале списка!\n");
    }
    else
    {
        char el = list->pointer->prev->data;
        printf("Элемент за указателем: %c", el);
        putchar('\n');
    }
    PrintList(list);
}

void ShowElementBehindPointer(List *list)
{
    IsEmpty(list);
    if (list->pointer == list->nodes->tail)
    {
        printf("Нельзя выполнить, так как р. у. находится в конце списка!\n");
    }
    else
    {
        char el = list->pointer->next->data;
        printf("Элемент за указателем: %c", el);
        putchar('\n');
    }
    PrintList(list);
}

void DeleteElementBeforePointer(List *list)
{
    Node2 *del;

    IsEmpty(list);
    if (list->pointer == list->nodes->head)
    {
        printf("Нельзя выполнить, так как р. у. находится в начале списка!\n");
    }
    else
    {
        del = list->pointer->prev;
        list->pointer->prev = del->prev;
        if (del->prev != NULL)
            del->prev->next = list->pointer;
        if (del == list->nodes->head)
            list->nodes->head = list->pointer;
        free(del);
    }
    PrintList(list);
}

void DeleteElementBehindPointer(List *list)
{
    Node2 *del;

    IsEmpty(list);
    if (list->pointer == list->nodes->tail)
    {
        printf("Нельзя выполнить, так как р. у. находится в конце списка!\n");
    }
    else
    {
        del = list->pointer->next;
        list->pointer->next = del->next;
        if (del->next != NULL)
            del->next->prev = list->pointer;
        if (del == list->nodes->tail)
            list->nodes->tail = list->pointer;
        free(del);
    }
    PrintList(list);
}

void TakeElementBeforePointer(List *list)
{
    IsEmpty(list);
    if (list->pointer == list->nodes->head)
    {
        printf("Нельзя выполнить, так как р. у. находится в начале списка!\n");
        PrintList(list);
    }
    else
    {
        list->taken_el = list->pointer->prev->data;
        list->has_taken_el = 1;
        printf("Элемент за указателем: %c", list->taken_el);
        putchar('\n');
        DeleteElementBeforePointer(list);
    }
}

void TakeElementBehindPointer(List *list)
{
    IsEmpty(list);
    if (list->pointer == list->nodes->tail)
    {
        printf("Нельзя выполнить, так как р. у. находится в конце списка!\n");
        PrintList(list);
    }
    else
    {
        list->taken_el = list->pointer->next->data;
        list->has_taken_el = 1;
        printf("Элемент за указателем: %c", list->taken_el);
        putchar('\n');
        DeleteElementBehindPointer(list);
    }
}

void ChangeElementBeforePointer(List *list)
{
    char new_value;

    IsEmpty(list);
    if (list->pointer == list->nodes->head)
    {
        printf("Нельзя выполнить, так как р. у. находится в начале списка!\n");
    }
    else
    {
        CLR_BUFFER;
        printf("Введите новое значение: ");
        if (!scanf(" %c", &new_value))
        {
            printf("Ошибка");
            return;
        }
        list->pointer->prev->data = new_value;
    }
    PrintList(list);
}

void ChangeElementBehindPointer(List *list)
{
    char new_value;

    IsEmpty(list);
    if (list->pointer == list->nodes->tail)
    {
        printf("Нельзя выполнить, так как р. у. находится в конце списка!\n");
    }
    else
    {
        CLR_BUFFER;
        printf("Введите новое значение: ");
        if (!scanf(" %c", &new_value))
        {
            printf("Ошибка");
            return;
        }
        list->pointer->next->data = new_value;
    }
    PrintList(list);
}

void AddElementBeforePointer(List *list)
{
    Node2 *new_el = malloc(sizeof(Node2));
    int charcnt = 0;
    char buffer;
    char ch;

    if (new_el == NULL)
    {
        printf("Ошибка выделения памяти!\n");
        return;
    }

    CLR_BUFFER;
    printf("Введите новый элемент: ");
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        buffer = ch;
        charcnt++;
    }
    if (charcnt != 1)
    {
        printf("Может быть добавлен только один символ!\n");
        free(new_el);
        PrintList(list);
        return;
    }
    new_el->data = buffer;
    new_el->prev = NULL;
    new_el->next = NULL;

    if (list->nodes->head == NULL)
    {
        list->nodes->head = list->nodes->tail = new_el;
        list->pointer = new_el;
        list->is_empty = 0;
    }
    else
    {
        new_el->prev = list->pointer->prev;
        new_el->next = list->pointer;
        list->pointer->prev = new_el;

        if (new_el->prev != NULL)
            new_el->prev->next = new_el;
        if (list->pointer == list->nodes->head)
            list->nodes->head = new_el;
    }
    PrintList(list);
}

void AddElementBehindPointer(List *list)
{
    Node2 *new_el = malloc(sizeof(Node2));
    int charcnt = 0;
    char buffer;
    char ch;

    if (new_el == NULL)
    {
        printf("Ошибка выделения памяти!\n");
        return;
    }

    CLR_BUFFER;
    printf("Введите новый элемент: ");
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        buffer = ch;
        charcnt++;
    }
    if (charcnt != 1)
    {
        printf("Может быть добавлен только один символ!\n");
        free(new_el);
        PrintList(list);
        return;
    }
    new_el->data = buffer;
    new_el->prev = NULL;
    new_el->next = NULL;

    if (list->nodes->head == NULL)
    {
        list->nodes->head = list->nodes->tail = new_el;
        list->pointer = new_el;
        list->is_empty = 0;
    }
    else
    {
        new_el->prev = list->pointer;
        new_el->next = list->pointer->next;
        list->pointer->next = new_el;

        if (new_el->next != NULL)
            new_el->next->prev = new_el;
        if (list->pointer == list->nodes->tail)
            list->nodes->tail = new_el;
    }
    PrintList(list);
}

void PrintList(List *list)
{
    Node2 *pos = list->nodes->head;

    if (pos == NULL)
    {
        printf("Список пуст.\n");
        return;
    }

    while (pos != NULL)
    {
        if (pos == list->pointer)
            printf("v");
        else
            printf(" ");
        pos = pos->next;
    }
    printf("\n");

    pos = list->nodes->head;
    while (pos != NULL)
    {
        printf("%c", pos->data);
        pos = pos->next;
    }
    printf("\n");

    pos = list->nodes->head;
    while (pos != NULL)
    {
        if (pos == list->pointer)
            printf("^");
        else
            printf(" ");
        pos = pos->next;
    }
    printf("\n");

    pos = list->nodes->tail;

    while (pos != NULL)
    {
        if (pos == list->pointer)
            printf("v");
        else
            printf(" ");
        pos = pos->prev;
    }
    printf("\n");

    pos = list->nodes->tail;
    while (pos != NULL)
    {
        printf("%c", pos->data);
        pos = pos->prev;
    }
    printf("\n");

    pos = list->nodes->tail;
    while (pos != NULL)
    {
        if (pos == list->pointer)
            printf("^");
        else
            printf(" ");
        pos = pos->prev;
    }
    printf("\n");
}

void EndWork(List *list)
{
    list->is_edit = 0;
    printf("Работа со списком закончена.\n");
}

void ExitProgramm(List *list)
{
    ClearList(list);
    free(list->nodes);

    if (list->has_taken_el)
    {
        printf("Взятый элемент: %c", list->taken_el);
        putchar('\n');
    }
    else
        printf("Значение взятого элемента отсутствует.\n");
}