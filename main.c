#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "sortmass.h"

int *createmass(unsigned char order, size_t N, int A, int B);//создать случайный динамический список

int main()//функции сортировки статических массивов
{
    int size, a, b;
    //размер массива заданный пользователем
    printf_s("Write down the size of Mass, left num border(min), right num border(max), splitting with Space\n");//, current max_size: %d\n
    if (scanf_s("%d %d %d", &size, &a, &b) != 3 || size <= 0 || b < a){ //32767 проверка для maxVal Rand
        printf_s("Incorrect input");
        return 1;//завершаем код (не использовать else)
    }

    //Выбор типа упорядоченности списка при создании
    printf("Type number of list orderliness:\n"
           "[1] - Упорядоченный\n"
           "[2] - Обратноупорядоченный\n"
           "[3] - Случайный\n");
    unsigned char typeorder; //0-->2**8-1(255)
    if (scanf_s("%hhu", &typeorder) != 1 || typeorder == 0 || typeorder > 3) {
        printf("Incorrect input");
        return 1;
    }

    //Выбор функции сортировки
    printf("Type number of function name:\n"
           "[1] - S1mpleSort\n"
           "[2] - ExchangeSort\n"
           "[3] - InsertionSort\n"
           "[4] - SelectionSort\n"
           "[5] - MergeSort\n");
    unsigned char typesort; //0-->2**8-1(255)
    if (scanf_s("%hhu", &typesort) != 1 || typesort == 0 || typesort > 5) {
        printf("Incorrect input");
        return 1;
    }

    int *ptr = createmass(typeorder, size, a, b);
    //if createmass != NULL;//выбор функции сортировки
    if (ptr){
        if (typesort == 1) {
            SimpleSort(ptr, size);//при вызове функции ее и тип аргументов не указывать
        }
        //if (typesort == 2) {
        //    ExchangeSort(ptr, size);
        //}
        //if (typesort == 3) {
        //    InsertionSort(ptr, size);
        //}
        //if (typesort == 4) {
        //    SelectionSort(ptr, size);
        //}
        //if (typesort == 5) {
        //    MergeSort();//пока нет
        //}
    }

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

int *createmass(unsigned char order, size_t N, int A, int B)//для динамических списков
{
    int *pa = (int *)calloc(N, sizeof(int));
    if (pa){
        //выбор типа упорядочения при инициализации - нет
        int difford;//переменная влияет на упорядоченность списка
        if (order == 1)

        //создание массива из случайных элементов:
        //создаем псевдослучайное зерно (предопределено)
        //беззнаковое целое от нынешнего времени (если раньше 1970 года то отрицательное) 0 -> 2**32-1
        //Сигнатура функции — void srand(unsigned int seed)
        //далее создаст rand от 0 -> RAND_MAX
        srand((unsigned int)time(NULL));
        int *crmfirstadrs = pa;
        int *crmlastadrs = pa + N;
        for(pa; pa < crmlastadrs; pa++){
            //приведем случайное число в границы выбранные пользователем
            //найдем осаток от деления на A+B-1
            *pa = A + rand() % (B - A + 1);//rand >=0,может быть ноль и -1. %(1-->..).
            //b>=a --> b - a = 0 --> .. + 1 = 1-->..
            //остаток от деления вернет число в разницу макс и мин начиная с 0.
            //мин + вернет в настоящий диапазон
        }
        crmlastadrs = NULL;
        pa = crmfirstadrs;
        crmfirstadrs = NULL;
        return pa;
    }
    else return pa;
}