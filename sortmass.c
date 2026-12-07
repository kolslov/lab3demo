#include "sortmass.h" //вставили весь текст файла

void SimpleSort(int *mas, size_t size) {
    int sizemas = size; //размер массива, жалоба на использовании size_t  в цикле while
    int *prevmaxmas = mas + sizemas - 1; //адрес последнего существующего элемента массива
    int *firstmas = mas; //адрес нулевого элемента
    while (mas < prevmaxmas) { //от первого до последнего элемента(относительно левого правого элемента пары),
        //размер больше на 1 чем последний элемент
        int rightelm = *(mas + 1);
        if (*mas > *(mas + 1)) { //нарушена упорядоченность
            int z = *mas; *mas = *(mas + 1); *(mas + 1) = z; mas = firstmas;
            //сохраняем один элемент с помощью 3й переменной, меняем значения элементов рядом стоящих между собой,
            //счетчик будет идти с начала массива
        }
        else mas++; //проверяем следующую пару
    } //return;//заглушка
}

void ExchangeSort(int *mas, size_t size) {
    int sizemas = size, *prevmaxmas = mas + sizemas - 1, *firstmas = mas;//аналогично simplesort
    //prevmaxmas предпоследний
    for (; mas < prevmaxmas; mas++) { //проходим по всем элементам массива
        int *jmas = mas; //присвоим новой переменной значение счетчика
        int rightelm = *(jmas++);//jmas поменяется только если выражение и слева jmas!
        while ( (jmas >= firstmas) && (*jmas > rightelm) ) { //если упорядоченность нарушена и j в пределах порядковых номеров массива
            int z = *jmas;
            *jmas = rightelm;
            Mass[j + 1] = z; //поменяем местами значения неправильно упорядоченных элементов
            --j; //так как найден элемент, значение которого меньше, чем наибольшего в уже упорядоченном списке вернемя к предыдущему элементу массива и сравним с полученным
        }
    }
}

void InsertionSort(int *mas, size_t size);

void SelectionSort(int *mas, size_t size);