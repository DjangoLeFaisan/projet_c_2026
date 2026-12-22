#include <string.h>
#include <direct.h>
#include <stdlib.h>
#include <stdio.h>
#include "commands.h"
#include "outils.h"

// Codes de retour : 0 = ok, 1 = argument absent, 2 = erreur système / introuvable, 3 = hors du dossier racine
int cd_command (const char* arg_1, const char* rootDir) {

    if (arg_1 == NULL || arg_1[0] == '\0') {
        return 1;
    }

    // Mémoriser l'emplacement actuel pour pouvoir revenir en arrière
    char previousDir[256];
    if (_getcwd(previousDir, sizeof(previousDir)) == NULL) {
        return 2;
    }

    // _chdir échoue si le dossier n'existe pas (ou n'est pas un dossier)
    if (_chdir(arg_1) != 0) {
        return 2;
    }

    // Vérifier que l'on est toujours dans le dossier racine
    char newDir[256];
    if (_getcwd(newDir, sizeof(newDir)) == NULL || !isInsideRoot(newDir, rootDir)) {
        _chdir(previousDir);
        return 3;
    }

    return 0;
}

int mkdir_command (const char* arg_1, const char* rootDir) {

    // Vérifier qu'on est dans le dossier du projet et que le chemin est valide
    char fullPath[256];
    int status = resolvePath(arg_1, rootDir, fullPath, sizeof(fullPath));
    if (status != 0) {
        return status;
    }

    // Appeler la fonction mkdir 
    if (_mkdir(fullPath) != 0) {
        return 2;
    }

    return 0;
}

int touch_command (const char* arg_1, const char* rootDir) {

    // Vérifier qu'on est dans le dossier du projet et que le chemin est valide
    char fullPath[256];
    int status = resolvePath(arg_1, rootDir, fullPath, sizeof(fullPath));
    if (status != 0) {
        return status;
    }

    // Créer le fichier s'il n'existe pas déjà
    FILE* f = fopen(fullPath, "a");
    if (f == NULL) {
        return 2;
    }
    fclose(f);

    return 0;
}