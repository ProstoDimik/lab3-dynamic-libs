#ifndef LOADER_H
#define LOADER_H

typedef void (*FillFunction)(void*, int, int);
typedef int (*ProcessFunction)(void*, int, int);
typedef void (*PrintFunction)(void*, int, int);
typedef void* (*AllocateFunction)(int, int);
typedef void (*FreeFunction)(void*, int);

class LibraryLoader {
private:
    void* libraryHandle;

public:
    LibraryLoader();
    ~LibraryLoader();

    bool loadLibrary(const char* libraryName);
    void unloadLibrary();

    FillFunction fillFunc;
    ProcessFunction processFunc;
    PrintFunction printFunc;
    AllocateFunction allocateFunc;
    FreeFunction freeFunc;

    bool isLoaded() const;
};

#endif