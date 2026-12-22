#include <string.h>
#include <stdlib.h>
#include "outils.h"

// Vérifie que "path" est la racine ou un de ses sous-dossiers
// (on teste aussi le caractère suivant pour ne pas accepter "C:\projet_2026_autre" quand la racine est "C:\projet_2026")
int isInsideRoot(const char* path, const char* rootDir) {
    size_t rootLen = strlen(rootDir);

    if (_strnicmp(path, rootDir, rootLen) != 0) {
        return 0;
    }

    return path[rootLen] == '\0' || path[rootLen] == '\\';
}

// Transforme "arg" en chemin absolu normalisé (écrit dans "dest") et vérifie qu'il est dans la racine
// Codes de retour : 0 = ok, 1 = argument absent, 2 = chemin invalide, 3 = hors du dossier racine
int resolvePath(const char* arg, const char* rootDir, char* dest, size_t destSize) {

    if (arg == NULL || arg[0] == '\0') {
        return 1;
    }

    // Chemin absolu normalisé (les ".." sont résolus, même si le chemin n'existe pas encore)
    if (_fullpath(dest, arg, destSize) == NULL) {
        return 2;
    }

    // Refuser tout ce qui n'est pas dans le dossier racine
    if (!isInsideRoot(dest, rootDir)) {
        return 3;
    }

    return 0;
}
