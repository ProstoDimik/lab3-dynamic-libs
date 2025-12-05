#ifndef MATRIX_LIB_H
#define MATRIX_LIB_H

#ifdef _WIN32
#ifdef MATRIXLIB_EXPORTS
#define MATRIX_API __declspec(dllexport)
#else
#define MATRIX_API __declspec(dllimport)
#endif
#else
#define MATRIX_API
#endif

extern "C" {
    MATRIX_API void fillMatrix(int** matrix, int rows, int cols);
    MATRIX_API int findSumOfMinNegative(int** matrix, int rows, int cols);
    MATRIX_API void printMatrix(int** matrix, int rows, int cols);
    MATRIX_API int** allocateMatrix(int rows, int cols);
    MATRIX_API void freeMatrix(int** matrix, int rows);
}

#endif