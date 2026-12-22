#ifndef OUTILS
#define OUTILS

#include <stddef.h>

int isInsideRoot(const char* path, const char* rootDir);
int resolvePath(const char* arg, const char* rootDir, char* dest, size_t destSize);

#endif
