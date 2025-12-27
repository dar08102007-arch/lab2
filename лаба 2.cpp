#include <iostream>
#include <cstdlib>
#include <chrono>
#include <vector>
#include <algorithm>

using namespace std;

const int MAX_ARRAY_SIZE = 100;

int menu() {
    int typeOfSort;
    cout
        << "Выберите тип сортировки, который хотите использовать: " << endl
        << "1) Bubble Sort (Пузырьковая сортировка)" << endl
        << "2) Shaker Sort (Шейкерная сортировка)" << endl
        << "3) Selection Sort (Сортировка выбором)" << endl
        << "4) Gnome Sort (Гномья сортировка)" << endl
        << "5) Quick Sort (Быстрая сортировка)" << endl;
    cin >> typeOfSort;
    return typeOfSort;
}

void getRandomArray(int* arr) {
    srand(time(NULL));
    for (int i = 0; i < MAX_ARRAY_SIZE; i++) arr[i] = rand() % 200 + (-100);
}

void printArray(int* arr) {
    for (int i = 0; i < MAX_ARRAY_SIZE; i++) cout << arr[i] << " ";
    cout << endl;
}

void bubbleSort(int* arr) {
    for (int i = 0; i < MAX_ARRAY_SIZE - 1; ++i) {
        for (int j = 0; j < MAX_ARRAY_SIZE - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) swap(arr[j], arr[j + 1]);
        }
    }
}

void shakerSort(int* arr) {
    int left = 0, right = MAX_ARRAY_SIZE - 1;
    while (left <= right) {
        for (int i = left; i < right; ++i) {
            if (arr[i] > arr[i + 1]) swap(arr[i], arr[i + 1]);
        }
        --right;

        for (int i = right; i > left; --i) {
            if (arr[i] < arr[i - 1]) swap(arr[i], arr[i - 1]);
        }
        ++left;
    }
}

void selectionSort(int* arr) {
    for (int i = 0; i < MAX_ARRAY_SIZE - 1; ++i) {
        int minIdx = i;
        for (int j = i + 1; j < MAX_ARRAY_SIZE; ++j) {
            if (arr[j] < arr[minIdx]) minIdx = j;
        }
        swap(arr[i], arr[minIdx]);
    }
}

void gnomeSort(int* arr) {
    int i = 0;
    while (i < MAX_ARRAY_SIZE) {
        if (i == 0 || arr[i - 1] <= arr[i]) ++i;
        else {
            swap(arr[i], arr[i - 1]);
            --i;
        }
    }
}

void quickSort(int* arr, int begin, int end) {
    if (begin >= end) return;

    int left = begin;
    int right = end;
    int mid = left + (right - left) / 2;

    while (left <= right) {
        while (arr[left] < arr[mid]) ++left;
        while (arr[right] > arr[mid]) --right;

        if (left <= right) {
            swap(arr[left], arr[right]);
            ++left;
            --right;
        }
    }

    if (left <= end) quickSort(arr, left, end);
    if (right >= begin) quickSort(arr, begin, right);
}

void getRandomSortedArray(int* arr) {
    getRandomArray(arr);
    bubbleSort(arr);
    cout << "Отсортированный массив: ";
    printArray(arr);
}

int binarySearch(int* arr, int num) {
    int left = 0, right = MAX_ARRAY_SIZE - 1;
    while (right >= left) {
        int mid = left + (right - left) / 2;
        if (num == arr[mid]) return mid;
        else if (num > arr[mid]) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

// Функция для сортировки части массива (используется в новом задании)
void bubbleSortPartial(int* arr, int size) {
    for (int i = 0; i < size - 1; ++i) {
        for (int j = 0; j < size - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) swap(arr[j], arr[j + 1]);
        }
    }
}

void mainMenu() {
    int arr[MAX_ARRAY_SIZE];
    getRandomArray(arr);
    int min, max;
    int choice;
    cout << "Введите номер задания (от 0 до 9) " << endl;
    cin >> choice;
    if (choice == 0) {
        printArray(arr);
        auto start = chrono::steady_clock::now();
        min = arr[0];
        max = arr[0];
        for (int i = 0; i < MAX_ARRAY_SIZE; ++i) {
            if (arr[i] > max) max = arr[i];
            if (arr[i] < min) min = arr[i];
        }
        auto end = chrono::steady_clock::now();
        auto duration = chrono::duration_cast<chrono::nanoseconds>(end - start).count();
        cout << "Время работы: " << duration << " наносекунд" << endl;
        int invertedArr[MAX_ARRAY_SIZE];
        cout << "Инвертированный массив: " << endl;
        for (int i = MAX_ARRAY_SIZE - 1, j = 0; i > -1; --i, ++j) invertedArr[j] = arr[i];
        printArray(invertedArr);
        start = chrono::steady_clock::now();
        min = invertedArr[0];
        max = invertedArr[0];
        for (int i = 0; i < MAX_ARRAY_SIZE; ++i) {
            if (invertedArr[i] > max) max = invertedArr[i];
            if (invertedArr[i] < min) min = invertedArr[i];
        }
        end = chrono::steady_clock::now();
        duration = chrono::duration_cast<chrono::nanoseconds>(end - start).count();
        cout << "Время работы: " << duration << " наносекунд" << endl;
        cout << endl;
        mainMenu();
    }
    else if (choice == 1) {
        cout << "Задание 1" << endl;
        printArray(arr);
        cout << endl;
        mainMenu();
    }
    else if (choice == 2) {
        cout << "Задание 2" << endl;
        printArray(arr);
        int typeOfSort = menu();
        if (typeOfSort == 1) {
            auto start = chrono::steady_clock::now();
            bubbleSort(arr);
            auto end = chrono::steady_clock::now();
            auto duration = chrono::duration_cast<chrono::nanoseconds>(end - start).count();
            printArray(arr);
            cout << "Время работы: " << duration << " наносекунд" << endl;
        }
        else if (typeOfSort == 2) {
            auto start = chrono::steady_clock::now();
            shakerSort(arr);
            auto end = chrono::steady_clock::now();
            auto duration = chrono::duration_cast<chrono::nanoseconds>(end - start).count();
            printArray(arr);
            cout << "Время работы: " << duration << " наносекунд" << endl;
        }
        else if (typeOfSort == 3) {
            auto start = chrono::steady_clock::now();
            selectionSort(arr);
            auto end = chrono::steady_clock::now();
            auto duration = chrono::duration_cast<chrono::nanoseconds>(end - start).count();
            printArray(arr);
            cout << "Время работы: " << duration << " наносекунд" << endl;
        }
        else if (typeOfSort == 4) {
            auto start = chrono::steady_clock::now();
            gnomeSort(arr);
            auto end = chrono::steady_clock::now();
            auto duration = chrono::duration_cast<chrono::nanoseconds>(end - start).count();
            printArray(arr);
            cout << "Время работы: " << duration << " наносекунд" << endl;
        }
        else if (typeOfSort == 5) {
            auto start = chrono::steady_clock::now();
            quickSort(arr, 0, MAX_ARRAY_SIZE - 1);
            auto end = chrono::steady_clock::now();
            auto duration = chrono::duration_cast<chrono::nanoseconds>(end - start).count();
            printArray(arr);
            cout << "Время работы: " << duration << " наносекунд" << endl;
        }
        else menu();
        cout << endl;
        mainMenu();
    }
    else if (choice == 3) {
        cout << "Задание 3" << endl;
        cout << "Неотсортированный массив: ";
        printArray(arr);
        auto start = chrono::steady_clock::now();
        min = arr[0];
        max = arr[0];
        for (int i = 1; i < MAX_ARRAY_SIZE; ++i) {
            if (arr[i] > max) max = arr[i];
            if (arr[i] < min) min = arr[i];
        }
        auto end = chrono::steady_clock::now();
        auto duration = chrono::duration_cast<chrono::nanoseconds>(end - start).count();
        cout <<
            "Минимальный элемент: " << min << endl <<
            "Максимальный элемент: " << max << endl <<
            "Время работы: " << duration << " наносекунд" << endl << endl;

        bubbleSort(arr);
        cout << "Отсортированный массив: ";
        printArray(arr);
        start = chrono::steady_clock::now();
        min = arr[0];
        max = arr[MAX_ARRAY_SIZE - 1];
        end = chrono::steady_clock::now();
        duration = chrono::duration_cast<chrono::nanoseconds>(end - start).count();
        cout <<
            "Минимальный элемент: " << arr[0] << endl <<
            "Максимальный элемент: " << arr[MAX_ARRAY_SIZE - 1] << endl <<
            "Время работы: " << duration << " наносекунд" << endl;

        cout << endl;
        mainMenu();
    }
    else if (choice == 4) {
        cout << "Задание 4" << endl;
        cout << "Неотсортированный массив: ";
        printArray(arr);
        auto start = chrono::steady_clock::now();
        min = arr[0];
        max = arr[0];
        for (int i = 0; i < MAX_ARRAY_SIZE; ++i) {
            if (arr[i] > max) max = arr[i];
            if (arr[i] < min) min = arr[i];
        }
        int mid = (min + max) / 2;
        cout << "Среднее значение: " << mid << endl;
        int i = 0;
        int counter = 0;
        cout << "Индексы элементов, равных среднему значению: ";
        for (int i = 0; i < MAX_ARRAY_SIZE; ++i)
        {
            if (arr[i] == mid) {
                cout << i << " ";
                counter++;
            }
        }
        auto end = chrono::steady_clock::now();
        auto duration = chrono::duration_cast<chrono::nanoseconds>(end - start).count();
        cout << endl <<
            "Количество элементов, равных среднему значению: " << counter << endl <<
            "Время работы: " << duration << " наносекунд" << endl << endl;
        i = 0;
        counter = 0;
        bubbleSort(arr);
        cout << "Отсортированный массив: ";
        printArray(arr);
        start = chrono::steady_clock::now();
        int midSorted = (arr[0] + arr[MAX_ARRAY_SIZE - 1]) / 2;
        cout <<
            "Среднее значение: " << midSorted << endl <<
            "Индексы элементов, равных среднему значению: ";
        for (int i = 0; arr[i] < midSorted && i < MAX_ARRAY_SIZE; i++) {
            if (arr[i] == midSorted) {
                cout << i << " ";
                counter++;
            }
        }
        end = chrono::steady_clock::now();
        duration = chrono::duration_cast<chrono::nanoseconds>(end - start).count();
        cout << endl <<
            "Количество элементов, равных среднему значению: " << counter << endl <<
            "Время работы: " << duration << " наносекунд" << endl << endl;
        mainMenu();
    }
    else if (choice == 5) {
        cout << "Задание 5" << endl;
        int a;
        getRandomSortedArray(arr);
        cout << "Введите число a: ";
        cin >> a;
        int i = 0;
        int counter = 0;
        do
        {
            if (arr[i] < a) counter++;
            i++;
        } while (i < MAX_ARRAY_SIZE);
        cout << "Количество элементов, меньше числа a: " << counter;
        cout << endl;
        mainMenu();
    }
    else if (choice == 6) {
        cout << "Задание 6" << endl;
        int b;
        getRandomSortedArray(arr);
        cout << "Введите число b: ";
        cin >> b;
        int i = 0;
        int counter = 0;
        do
        {
            if (arr[i] > b) counter++;
            i++;
        } while (i < MAX_ARRAY_SIZE);
        cout << "Количество элементов, больше числа b: " << counter;
        cout << endl;
        mainMenu();
    }
    else if (choice == 7) {
        cout << "Задание 7" << endl;
        int num;
        getRandomSortedArray(arr);
        cout << "Введите число, которое нужно найти: " << endl;
        cin >> num;
        if (binarySearch(arr, num) == -1) cout << "Введённого числа нет в массиве" << endl;
        else cout << "Введённое число есть в массиве" << endl;
        cout << endl;
        mainMenu();
    }
    else if (choice == 8) {
        cout << "Задание 8" << endl;
        printArray(arr);
        int index1, index2;
    num8: cout << "Введите индексы элементов, которые хотите поменять местами: ";
        cin >> index1 >> index2;
        auto start = chrono::steady_clock::now();
        if (index1 < 0 || index2 < 0 || index1 >(MAX_ARRAY_SIZE - 1) || index2 >(MAX_ARRAY_SIZE - 1)) {
            cout << "Неверный индекс" << endl;
            goto num8;
        }
        swap(arr[index1], arr[index2]);
        auto end = chrono::steady_clock::now();
        auto duration = chrono::duration_cast<chrono::nanoseconds>(end - start).count();
        printArray(arr);
        cout << "Время работы: " << duration << " наносекунд" << endl << endl;
        mainMenu();
    }
    else if (choice == 9) {
        cout << "ИДЗ: Разделение массива по четным/нечетным индексам" << endl;
        cout << "Исходный массив: ";
        printArray(arr);

        auto start = chrono::steady_clock::now();

        // Создаем массивы для четных и нечетных индексов
        vector<int> evenIndexArr;  // четные индексы (0, 2, 4...)
        vector<int> oddIndexArr;   // нечетные индексы (1, 3, 5...)

        for (int i = 0; i < MAX_ARRAY_SIZE; i++) {
            if (i % 2 == 0) {
                evenIndexArr.push_back(arr[i]);
            }
            else {
                oddIndexArr.push_back(arr[i]);
            }
        }

        // Сортируем оба массива
        sort(evenIndexArr.begin(), evenIndexArr.end());
        sort(oddIndexArr.begin(), oddIndexArr.end());

        auto end = chrono::steady_clock::now();
        auto duration = chrono::duration_cast<chrono::nanoseconds>(end - start).count();

        // Выводим отсортированные массивы
        cout << "Массив с четных индексов (отсортированный): ";
        for (int num : evenIndexArr) cout << num << " ";
        cout << endl;

        cout << "Массив с нечетных индексов (отсортированный): ";
        for (int num : oddIndexArr) cout << num << " ";
        cout << endl;

        // Вычисляем медианные значения
        double medianEven, medianOdd;

        int sizeEven = evenIndexArr.size();
        if (sizeEven % 2 == 0) {
            medianEven = (evenIndexArr[sizeEven / 2 - 1] + evenIndexArr[sizeEven / 2]) / 2.0;
        }
        else {
            medianEven = evenIndexArr[sizeEven / 2];
        }

        int sizeOdd = oddIndexArr.size();
        if (sizeOdd % 2 == 0) {
            medianOdd = (oddIndexArr[sizeOdd / 2 - 1] + oddIndexArr[sizeOdd / 2]) / 2.0;
        }
        else {
            medianOdd = oddIndexArr[sizeOdd / 2];
        }

        cout << "Медиана массива с четных индексов: " << medianEven << endl;
        cout << "Медиана массива с нечетных индексов: " << medianOdd << endl;
        cout << "Время работы: " << duration << " наносекунд" << endl << endl;

        mainMenu();
    }
    else mainMenu();
}

int main() {
    setlocale(0, "RU");
    mainMenu();
    return 0;
}