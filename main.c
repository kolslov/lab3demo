#include <stdio.h>
#include <stdlib.h>
#include <time.h>//
#include <windows.h>//consoleoutput
#include "sortmass.h"

int *createmass(int order, size_t N, int A, int B);//создать случайный динамический список

int main()//Функции сортировки динамических списков
{
    SetConsoleOutputCP(CP_UTF8);//русский язык

    //Ввод пользователем следующих данных
    int size, a, b, typeorder, typesort; //кол-во элементов + диапазон,
    //тип порядка и сортировки
    printf_s("Напиши размер массива и минимальное число диапазона,\n"
             "максимальное число диапазона, разделяя Пробелом\n"
             "(для типа порядка и сортировки тоже),\n"
             "длина диапазона <= %d\n",RAND_MAX
    );// RAND_MAX_VAL = 32767
    printf_s(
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
    if (scanf_s("%d %d %d %d %d", &size, &a, &b, &typeorder, &typesort) != 5 || size <= 0 || b < a ||
        (b - a + 1) > RAND_MAX || typeorder <= 0 || typeorder > 3 || typesort <= 0 || typesort > 5) {
        printf_s("Incorrect input");
        return 1;//завершаем код (не использовать else)
    }
    if ((typeorder == 1 || typeorder == 2) && ((b - a + 1) < size )) {
        printf_s("Упорядоченный/Обратноупорядоченный нельзя выбрать,\n"
                 "длина диапазона < размера списка");
        return 1;
    }
    srand((unsigned int)time(NULL));//далее для
    //псевдослучайной генерации
    if (size == 1) {//список в 1 символ
        int ans = a + rand() % (b - a + 1);
        printf("%d", ans);
        return 0;
    }

    //Выбор функции сортировки
    int *ptr = createmass(typeorder, size, a, b);
    if (ptr) {//(if createmass != NULL; size = 1 - sorted)
        clock_t start = clock();
        if (typesort == 1) {
            SimpleSort(ptr, size);
            //при вызове функции ее и тип аргументов не указывать!
        }
        if (typesort == 2) {
            ExchangeSort(ptr, size);
        }
        if (typesort == 3) {
            InsertionSort(ptr, size);//
        }
        if (typesort == 4) {
            SelectionSort(ptr, size);//
        }
        if (typesort == 5) {
            MergeSort(ptr, size);
        }
        clock_t end = clock();
        double elapsed_ms = ((double)(end - start) / CLOCKS_PER_SEC) * 1000.0;
        //CLOCKS_PER_SEC это константа из <time.h>, которая говорит, сколько тиков помещается в одной секунде
        double elapsed_sec = (double)(end - start) / CLOCKS_PER_SEC;
        printf_s("\nВремя сортировки: %.3f мс (%.6f с)\n", elapsed_ms, elapsed_sec);
    }
    else {
        printf("Не может найти упорядоченный участок памяти для заданного кол-ва байт");
        return 1;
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