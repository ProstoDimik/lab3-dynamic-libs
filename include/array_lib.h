#ifndef ARRAY_LIB_H
#define ARRAY_LIB_H

#ifdef _WIN32
#ifdef ARRAYLIB_EXPORTS
#define ARRAY_API __declspec(dllexport)
#else
#define ARRAY_API __declspec(dllimport)
#endif
#else
#define ARRAY_API
#endif

extern "C" {
    ARRAY_API void fillArray(int* arr, int size);
    ARRAY_API int findSumOfMinNegative(int* arr, int size);
    ARRAY_API void printArray(int* arr, int size);
}

#endif