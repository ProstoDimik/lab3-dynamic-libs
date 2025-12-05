#include "../include/loader.h"
#include <iostream>

#include <dlfcn.h>
#define DLOPEN(path) dlopen(path, RTLD_LAZY)
#define DLSYM(handle, sym) dlsym(handle, sym)
#define DLCLOSE(handle) dlclose(handle)
#define DLERROR() dlerror()

LibraryLoader::LibraryLoader() : libraryHandle(nullptr) {}

LibraryLoader::~LibraryLoader() {
    unloadLibrary();
}

bool LibraryLoader::loadLibrary(const char* libraryName) {
    unloadLibrary();

    libraryHandle = DLOPEN(libraryName);
    if (!libraryHandle) {
        std::cerr << "Ошибка загрузки библиотеки: " << DLERROR() << std::endl;
        return false;
    }

    fillFunc = reinterpret_cast<FillFunction>(reinterpret_cast<void*>(DLSYM(libraryHandle, "fillArray")));
    if (!fillFunc) fillFunc = (FillFunction)DLSYM(libraryHandle, "fillMatrix");

    processFunc = (ProcessFunction)DLSYM(libraryHandle, "findSumOfMinNegative");
    printFunc = (PrintFunction)DLSYM(libraryHandle, "printArray");
    if (!printFunc) printFunc = (PrintFunction)DLSYM(libraryHandle, "printMatrix");

    allocateFunc = (AllocateFunction)DLSYM(libraryHandle, "allocateMatrix");
    freeFunc = (FreeFunction)DLSYM(libraryHandle, "freeMatrix");

    if (!fillFunc || !processFunc || !printFunc) {
        std::cerr << "Ошибка: не все функции найдены в библиотеке" << std::endl;
        unloadLibrary();
        return false;
    }

    return true;
}

void LibraryLoader::unloadLibrary() {
    if (libraryHandle) {
        DLCLOSE(libraryHandle);
        libraryHandle = nullptr;
    }
}

bool LibraryLoader::isLoaded() const {
    return libraryHandle != nullptr;
}