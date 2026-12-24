#include <string.h>
#include <stdlib.h>
#include "tools.h"

// Vérifie que "sPath" est la racine ou un de ses sous-dossiers
// (on teste aussi le caractère suivant pour ne pas accepter "C:\projet_2026_autre" quand la racine est "C:\projet_2026")
int fIsInsideRoot(const char* sPath, const char* sRootDir) {
    size_t uiRootLength = strlen(sRootDir);

    if (_strnicmp(sPath, sRootDir, uiRootLength) != 0) {
        return 0;
    }

    return sPath[uiRootLength] == '\0' || sPath[uiRootLength] == '\\';
}

// Transforme "sArg" en chemin absolu normalisé (écrit dans "sDest") et vérifie qu'il est dans la racine
// Codes de retour : 0 = ok, 1 = argument absent, 2 = chemin invalide, 3 = hors du dossier racine
int fResolvePath(const char* sArg, const char* sRootDir, char* sDest, size_t uiDestSize) {

    if (sArg == NULL || sArg[0] == '\0') {
        return 1;
    }

    // Chemin absolu normalisé (les ".." sont résolus, même si le chemin n'existe pas encore)
    if (_fullpath(sDest, sArg, uiDestSize) == NULL) {
        return 2;
    }

    // Refuser tout ce qui n'est pas dans le dossier racine
    if (!fIsInsideRoot(sDest, sRootDir)) {
        return 3;
    }

    return 0;
}
