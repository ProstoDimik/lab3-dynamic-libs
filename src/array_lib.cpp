#define ARRAYLIB_EXPORTS
#include "../include/array_lib.h"
#include <iostream>
#include <random>
#include <climits>

void fillArray(int* arr, int size) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(-50, 50);

    for (int i = 0; i < size; ++i) {
        arr[i] = dist(gen);
    }
}

int findSumOfMinNegative(int* arr, int size) {
    int minNegative = 0;

    for (int i = 0; i < size; ++i) {
        if (arr[i] < 0) {
            minNegative = arr[i];
            break;
        }
    }

    if (minNegative == 0) {
        return 0;
    }

    for (int i = 0; i < size; ++i) {
        if (arr[i] < 0 && arr[i] < minNegative) {
            minNegative = arr[i];
        }
    }

    int sum = 0;
    for (int i = 0; i < size; ++i) {
        if (arr[i] == minNegative) {
            sum += arr[i];
        }
    }

    return sum;
}

void printArray(int* arr, int size) {
    const int elementsPerLine = 10;

    for (int i = 0; i < size; ++i) {
        std::cout << arr[i] << "\t";
        if ((i + 1) % elementsPerLine == 0) {
            std::cout << std::endl;
        }
    }
    std::cout << std::endl;
}