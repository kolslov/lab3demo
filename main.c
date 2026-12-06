#include <stdio.h>
#include "sortmass.h"

//int *createmass(void);//создать массив/список

int main()//функции сортировки статических массивов
{
    //Ввод массива
    const int n = 100;//размер - целочисленная константа
    int size, Mass[n];//инициализация массива, элементы массива соответствуют объявленному типу (int)
    //массив хранит n нулей
    //размер массива заданный пользователем
    printf_s("Write down the size of Mass, current max_size: %d\n", n);
    if (scanf_s("%d", &size) != 1 || size <= 0 || size > n) {
        printf_s("Incorrect input");
        return 1;//завершаем код (не использовать else)
    }
    printf_s("Write down mass elements - integers splitting with Enter\n");
    int i = 0;//инициализация счетчика порядкового номера массива
    for (; i < size; i++){//блок инициализации можно пропустить
        scanf_s("%d", &Mass[i]);//проблема Enter при \n
    }

    //Выбор функции сортировки
    printf("Type number of function name:\n"
           "[1] - S1mpleSort\n"
           "[2] - ExchangeSort\n"
           "[3] - InsertionSort\n"
           "[4] - SelectionSort\n"
           "[5] - MergeSort\n");
    int typesort;
    if (scanf_s("%d", &typesort) != 1) {
        printf("Incorrect input");
        return 1;
    }
    int *ptr = Mass;
    //int *createmass(void);
    //if createmass != NULL;//выбор функции сортировки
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

    //Вывод отсортированного массива
    //проверим правильность выполнения
    for (i = 0; i < size; i++) {
        printf_s("%d ", Mass[i]);//массив не вывести, выведем каждый элемент
    }
    ptr = NULL;//освобождаем память??
}

//int *createmass(void){//для динамических списков
//    return NULL;
//}