#include <iostream>
#include <cstdlib>
#include "../include/loader.h"

#ifdef _WIN32
#define ARRAY_LIB "array_lib.dll"
#define MATRIX_LIB "matrix_lib.dll"
#else
#define ARRAY_LIB "./libarray_lib.so"
#define MATRIX_LIB "./libmatrix_lib.so"
#endif

void workWithArray() {
    LibraryLoader loader;
    if (!loader.loadLibrary(ARRAY_LIB)) {
        std::cout << "Не удалось загрузить библиотеку для работы с массивом" << std::endl;
        return;
    }

    const int ARRAY_SIZE = 76;
    int* array = new int[ARRAY_SIZE];

    loader.fillFunc(array, ARRAY_SIZE, 0);

    std::cout << "Сгенерированный массив B(76):" << std::endl;
    loader.printFunc(array, ARRAY_SIZE, 0);

    int result = loader.processFunc(array, ARRAY_SIZE, 0);
    std::cout << "Сумма наименьших отрицательных элементов массива: " << result << std::endl;

    delete[] array;
}

void workWithMatrix() {
    LibraryLoader loader;
    if (!loader.loadLibrary(MATRIX_LIB)) {
        std::cout << "Не удалось загрузить библиотеку для работы с матрицей" << std::endl;
        return;
    }

    const int ROWS = 7;
    const int COLS = 8;

    int** matrix = (int**)loader.allocateFunc(ROWS, COLS);

    loader.fillFunc(matrix, ROWS, COLS);

    std::cout << "Сгенерированная матрица A(7x8):" << std::endl;
    loader.printFunc(matrix, ROWS, COLS);

    int result = loader.processFunc(matrix, ROWS, COLS);
    std::cout << "Сумма наименьших отрицательных элементов матрицы: " << result << std::endl;

    loader.freeFunc(matrix, ROWS);
}

void showMenu() {
    std::cout << "\n=== Меню ===" << std::endl;
    std::cout << "1. Работа с массивом B(76)" << std::endl;
    std::cout << "2. Работа с матрицей A(7x8)" << std::endl;
    std::cout << "3. Выход" << std::endl;
    std::cout << "Выберите опцию: ";
}

int main() {
    setlocale(LC_ALL, "rus");

    int choice;
    do {
        showMenu();
        std::cin >> choice;

        switch (choice) {
        case 1:
            workWithArray();
            break;
        case 2:
            workWithMatrix();
            break;
        case 3:
            std::cout << "Выход из программы." << std::endl;
            break;
        default:
            std::cout << "Неверный выбор. Попробуйте снова." << std::endl;
            break;
        }
    } while (choice != 3);

    return 0;
}