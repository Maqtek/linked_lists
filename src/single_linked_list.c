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

typedef struct Node
{
    char data;
    struct Node *next;
} Node;

typedef struct LinkedList
{
    Node *head;
    Node *tail;
} LinkedList;

typedef struct List
{
    LinkedList *nodes;
    Node *pointer;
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
void IsPointerAtStartOrEnd(List *);
void MovePointerRight(List *);
void ShowElementBehindPointer(List *);
void DeleteElementBehindPointer(List *);
void TakeElementBehindPointer(List *);
void ChangeElementBehindPointer(List *);
void AddElementBehindPointer(List *);
void PrintList(List *);
void EndWork(List *);
void ExitProgramm(List *);

int main(void)
{
    List list = {NULL, NULL, 0, 1, '\0', 0};
    int is_running = 1;

    setlocale(LC_ALL, "Russian");

    list.nodes = malloc(sizeof(LinkedList));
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
5. Р.у.находится в начале списка или в конце?\n \
6. Передвинуть р.у. списка вправо\n \
7. Показать значение элемента за р.у.\n \
8. Удалить элемент списка за р.у.\n \
9. Взять элемент из списка за р.у.\n \
10. Изменить значение элемента за р.у.\n \
11. Добавить элемент за р.у.\n \
12. Распечатать список\n \
13. Закончить работу со списком\n \
14. Закончить работу программы\n \
\n\
Выберите действие: ");

    if (!scanf("%d", &action))
    {
        printf("Неверный ввод\n");
        CLR_BUFFER;
        return 1;
    }

    if (list->is_edit == 0)
        switch (action)
        {

        case 1:
            StartWork(list);
            return 1;
        case 14:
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
            IsPointerAtStartOrEnd(list);
            return 5;
        case 6:
            MovePointerRight(list);
            return 6;
        case 7:
            ShowElementBehindPointer(list);
            return 7;
        case 8:
            DeleteElementBehindPointer(list);
            return 8;
        case 9:
            TakeElementBehindPointer(list);
            return 9;
        case 10:
            ChangeElementBehindPointer(list);
            return 10;
        case 11:
            AddElementBehindPointer(list);
            return 11;
        case 12:
            PrintList(list);
            return 12;
        case 13:
            EndWork(list);
            return 13;
        case 14:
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
    Node *cur = list->nodes->head;

    while (cur != NULL)
    {
        Node *next = cur->next;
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

void DeleteElementBehindPointer(List *list)
{
    Node *del;

    IsEmpty(list);
    if (list->pointer == list->nodes->tail)
    {
        printf("Нельзя выполнить, так как р. у. находится в конце списка!\n");
    }
    else
    {
        del = list->pointer->next;
        list->pointer->next = del->next;
        if (del == list->nodes->tail)
            list->nodes->tail = list->pointer;
        free(del);
    }
    PrintList(list);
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

void ChangeElementBehindPointer(List *list)
{
    char new_value;

    IsEmpty(list);
    CLR_BUFFER;
    printf("Введите новое значение: ");
    if (!scanf("%c", &new_value))
    {
        printf("Ошибка");
        return;
    }
    list->pointer->next->data = new_value;
    PrintList(list);
}

void AddElementBehindPointer(List *list)
{
    Node *new_el = malloc(sizeof(Node));
    int charcnt = 0;
    char buffer;
    char ch;

    if (new_el == NULL)
    {
        printf("Ошибка выделения памяти!\n");
        return;
    }

    CLR_BUFFER;
    printf("ВВедите новый элемент: ");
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
    new_el->next = NULL;

    if (list->nodes->head == NULL)
    {
        list->nodes->head = list->nodes->tail = new_el;
        list->pointer = new_el;
        list->is_empty = 0;
    }
    else
    {
        new_el->next = list->pointer->next;
        list->pointer->next = new_el;

        if (list->pointer == list->nodes->tail)
            list->nodes->tail = new_el;
    }
    PrintList(list);
}

void PrintList(List *list)
{
    Node *pos = list->nodes->head;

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