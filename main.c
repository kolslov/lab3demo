#include <stdio.h>
#include <stdlib.h>
#include <time.h>//
#include <windows.h>//consoleoutput
#include "sortmass.h"
#include <string.h>
#define MAX_ROWS 100

int *createmass(int order, size_t N, int A, int B);//создать случайный динамический список

typedef enum TypeOrderData
{
    ORDER_UP = 0,   // по возрастанию (упорядоченный)
    ORDER_DOWN = 1, // по убыванию (обратноупорядоченный)
    ORDER_RAND = 2  // случайный
} TypeOrderData;

typedef struct DataSort //type def для понятного обращения в программе (создает псевдоним)
{
    char nameSort[100]; // Название алгоритма сортировки
    TypeOrderData type; // Способ заполнения массива
    int size;           // Размер массива
    double time;        // Время работы сортировки (мс)
} DataSort;

static const char *OrderToString(TypeOrderData type)
{
    switch (type)
    {
    case ORDER_UP:   return "По возрастанию";
    case ORDER_DOWN: return "По убыванию";
    case ORDER_RAND: return "Случайный";
    default:         return "Неизвестно";// программа не сломается при попадании другого числа
    }
}

void InitIndex(int *masIX, int count)
{
    for (int i = 0; i < count; i++){masIX[i] = i;}// перестановка индексов (изначально все нули)
}

/*Индексная сортировка таблицы по полю:
1 - nameSort, 2 - type, 3 - size, 4 - time*/
void SortInfoTab(const DataSort *tab, int *masIX, int count, int field)//const защита от изменений в структуре
{
    // сортируем на основе пузырьковой сортировки (максимальное переносим в конец списка)
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = 0; j < count - 1 - i; j++)
        {
            int needSwap = 0;
            int idxA = masIX[j];
            int idxB = masIX[j + 1];

            switch (field)//по какому столбцу сортируем
            {
            case 1:
                if (strcmp(tab[idxA].nameSort, tab[idxB].nameSort) > 0)
                    needSwap = 1;
                break;
            case 2:
                if (tab[idxA].type > tab[idxB].type)
                    needSwap = 1;
                break;
            case 3:
                if (tab[idxA].size > tab[idxB].size)
                    needSwap = 1;
                break;
            case 4:
                if (tab[idxA].time > tab[idxB].time)
                    needSwap = 1;
                break;
            default:
                return;
            }

            if (needSwap)// меняем индексы чтобы потом поменялись строки в таблице
            {
                int tmp = masIX[j];
                masIX[j] = masIX[j + 1];
                masIX[j + 1] = tmp;
            }
        }
    }
}


void PrintInfoTab(const DataSort *tab, const int *masIX, int count)
{
    printf_s("---------------------------------------------------------------------\n");
    printf_s("| №  | Алгоритм       | Тип заполнения  | Размер   | Время (мс)     |\n");
    printf_s("---------------------------------------------------------------------\n");
    for (int i = 0; i < count; i++)
    {
        const DataSort *row = &tab[masIX[i]];//такого же типа как tab
        printf_s("| %2d | %-14s | %-27s | %8d | %14.3f |\n",
                 i + 1,
                 row->nameSort,
                 OrderToString(row->type),
                 row->size,
                 row->time);
    }
    printf_s("---------------------------------------------------------------------\n");
}

int main()//Функции сортировки динамических списков
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);//русский язык

    //Ввод пользователем следующих данных ! убрать typeorder typesort
    int size, a, b, typeorder, typesort; //кол-во элементов + диапазон,
    //тип порядка и сортировки
    printf_s("Напиши размер массива и минимальное число диапазона,\n"
             "максимальное число диапазона, разделяя Пробелом\n"
             "(для типа порядка и сортировки тоже),\n"
             "длина диапазона <= %d\n",RAND_MAX
             );// RAND_MAX_VAL = 32767
    printf_s(// ! убрать
        "Напиши номер типа упорядоченности (без []):\n"
        "[1] - Упорядоченный\n"
        "[2] - Обратноупорядоченный\n"
        "P.S. 1/2 можно выбрать если длина диапазона >= размера списка\n"
        "[3] - Случайный\n"
        "Напиши номер функции сортировки (без []):\n"
        "[1] - S1mpleSort\n"
        "[2] - ExchangeSort\n"
        "[3] - InsertionSort\n"
        "[4] - SelectionSort\n"
        "[5] - MergeSort\n"
        );
    if (scanf("%d %d %d %d %d", &size, &a, &b, &typeorder, &typesort) != 5 || size <= 0 || b < a ||
        (b - a + 1) > RAND_MAX || typeorder <= 0 || typeorder > 3 || typesort <= 0 || typesort > 5) {
        printf_s("Incorrect input");
        return 1;//завершаем код (не использовать else)
    }
    if ((typeorder == 1 || typeorder == 2) && ((b - a + 1) < size )) {// ! разрешить для упорядоченного
        printf_s("Упорядоченный/Обратноупорядоченный нельзя выбрать,\n"
                 "длина диапазона < размера списка");
        return 1;
    }

    double mstime[15] = {0};

    DataSort InfoTab[MAX_ROWS] = {
        { "SimpleSort",    ORDER_UP,   size, mstime[0] },
        { "SimpleSort",    ORDER_DOWN, size, mstime[1] },
        { "SimpleSort",    ORDER_RAND, size, mstime[2] },
        { "ExchangeSort",  ORDER_UP,   size, mstime[3] },
        { "ExchangeSort",  ORDER_DOWN, size, mstime[4] },
        { "ExchangeSort",  ORDER_RAND, size, mstime[5] },
        { "InsertionSort", ORDER_UP,   size, mstime[6] },
        { "InsertionSort", ORDER_DOWN, size, mstime[7] },
        { "InsertionSort", ORDER_RAND, size, mstime[8] },
        { "SelectionSort", ORDER_UP,   size, mstime[9] },
        { "SelectionSort", ORDER_DOWN, size, mstime[10] },
        { "SelectionSort", ORDER_RAND, size, mstime[11] },
        { "MergeSort",     ORDER_UP,   size, mstime[12] },
        { "MergeSort",     ORDER_DOWN, size, mstime[13] },
        { "MergeSort",     ORDER_RAND, size, mstime[14] }
    };// ! далее нужно удалить mstime[]

    //Выбор функции сортировки
    int *ptr = createmass(typeorder, size, a, b);
    if (ptr) {//(if createmass != NULL; size = 1 - sorted)
        free(ptr);
        ptr = NULL;
        for(int i = 1; i < 4; i++) {
            ptr = createmass(typeorder, size, a, b);
            int j = 1;
            for(; j < 6; j++) {
                clock_t start = clock();
                switch (j) {
                case 1:
                    SimpleSort(ptr, size);
                    //при вызове функции ее и тип аргументов не указывать!
                    break;
                case 2:
                    ExchangeSort(ptr, size);
                    break;
                case 3:
                    InsertionSort(ptr, size);
                    break;
                case 4:
                    SelectionSort(ptr, size);
                    break;
                case 5:
                    MergeSort(ptr, size);
                    break;
                }
                clock_t end = clock();
                InfoTab[j + 5 * (i - 1) - 1].time = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;
                //CLOCKS_PER_SEC это константа из <time.h>, которая говорит, сколько тиков помещается в одной секунде
            }
            free(ptr);
            ptr = NULL;
        }
    }
    else {
        printf("Не может найти упорядоченный участок памяти для заданного кол-ва байт");
        return 1;
    }

    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    const int count = 15;
    int orderIX[MAX_ROWS] = {0};
    InitIndex(orderIX, count);

    int field = -1;
    do
    {
        printf_s("\nСортировать таблицу по полю:\n"
                 "1 - Название алгоритма\n"
                 "2 - Тип заполнения\n"
                 "3 - Размер массива\n"
                 "4 - Время работы (мс)\n"
                 "0 - Выход\n"
                 "Выбор: ");
        if (scanf("%d", &field) != 1)
        {
            break;
        }

        if (field >= 1 && field <= 4)
        {
            SortInfoTab(InfoTab, orderIX, count, field);
            PrintInfoTab(InfoTab, orderIX, count);
        }
        else if (field != 0)
        {
            printf_s("Некорректный пункт меню.\n");
        }
    } while (field != 0);

    return 0;

    // ! убрать
    //Вывод отсортированного массива
    //проверим правильность выполнения
    int *firstadrs = ptr;
    int *lastadrs = ptr + size;
    for (ptr; ptr < lastadrs; ptr++) {
        printf_s("%d ", *ptr);//массив не вывести, выведем каждый элемент
    }
    lastadrs = NULL;
    ptr = firstadrs;
    firstadrs = NULL;
    free(ptr);//после цикла указываем на несуществующий элемент списка
    ptr = NULL;//удалить(нет смысла), но не будем указывать на старый участок памяти (очищенный)
}

int *createmass(int order, size_t N, int A, int B)//для динамических списков
{
    int *pa = (int *)calloc(N, sizeof(int));
    if (pa){
        //Создание массива из случайных элементов:
        //создаем псевдослучайное зерно (предопределено)
        //беззнаковое целое от нынешнего времени (если раньше 1970 года то отрицательное) 0 -> 2**32-1
        //Сигнатура функции — void srand(unsigned int seed)
        //далее создаст rand от 0 -> RAND_MAX
        int *crmfirstadrs = pa;
        int *crmlastadrs = pa + N;

        //Выбор типа упорядочения при инициализации
        if (order == 1) {
            for(pa; pa < crmlastadrs; pa++) {
                if (N != (B - A + 1)) {
                    *pa = A + rand() % (B - A + 1 - (N - 1));
                    A = *pa + 1;
                }
                else {
                    *pa = A; A++;
                }
                --N;
            }
        }
        if (order == 2) {//обратноупорядоченный
            //переменная влияет на упорядоченность списка
            //цикл создания массива
            for(pa; pa < crmlastadrs; pa++) {
                //приведем случайное число в границы выбранные пользователем
                //найдем остаток от деления на A+B-1
                if (N != (B - A + 1)) {
                    *pa = B - rand() % (B - A + 1 - (N - 1));//rand >=0,может быть ноль и -1. %(1-->..).
                    B = *pa - 1;
                    //b> = a --> b - a = 0 --> .. + 1 = 1-->..
                    //остаток от деления вернет число в разницу макс и мин начиная с 0.
                    //max + вернет в настоящий диапазон
                }
                else {
                    *pa = B; --B;
                }
                --N;
            }
        }
        if (order == 3) {
            for(pa; pa < crmlastadrs; pa++) {
                *pa = A + rand() % (B - A + 1);
            }
        }

        //очистка памяти
        crmlastadrs = NULL;
        pa = crmfirstadrs;
        crmfirstadrs = NULL;
        //return pa;
    }
    //else return pa;
    return pa;
}