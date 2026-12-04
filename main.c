#include <stdio.h>
#include "sortmass.h"

int *createmass(void);//создать массив/список

int main()//функции сортировки массивов
{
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
    int *createmass(void);
    //if createmass != NULL;//выбор функции сортировки
    if (typesort == 1) {
        //void SimpleSort(int *createmass, size);
    }
    if (typesort == 2) {
        //void ExchangeSort(int *createmass, size);
    }
    if (typesort == 3) {
        //void InsertionSort(int *createmass, size);
    }
    if (typesort == 4) {
        //void SelectionSort(int *createmass, size);
    }
    if (typesort == 5) {
        //void MergeSort(int *createmass, size);
    }
}

int *createmass(void){
    return NULL;
}