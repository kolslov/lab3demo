#include "sortmass.h" //вставили весь текст файла

void SimpleSort(int *mas, size_t size){
    int sizemas = size;//размер массива, жалоба на использовании size_t  в цикле while
    int *maxmas = mas + sizemas;//адрес последнего несуществующего элемента массива
    int *firstmas = mas;//адрес нулевого элемента
    while (mas < maxmas - 1) {//от первого до последнего элемента(относительно левого правого элемента пары),
        //размер больше на 1 чем последний элемент
        if (*mas > *(mas+1)) {//нарушена упорядоченность
            int z = *mas; *mas = *(mas + 1); *(mas + 1) = z; mas = firstmas;
            //сохраняем один элемент с помощью 3й переменной, меняем значения элементов рядом стоящих между собой,
            //счетчик будет идти с начала массива
        }
        else mas++;//проверяем следующую пару
    }
    return;//заглушка
}


void ExchangeSort(int *mas, size_t size);


void InsertionSort(int *mas, size_t size);


void SelectionSort(int *mas, size_t size);