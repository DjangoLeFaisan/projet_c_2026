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

int cp_command (const char* arg_1, const char* arg_2, const char* rootDir) {

    char sourcePath[256];
    char destPath[256];

    // Vérifier si les deux chemins sont valides et différents
    if (resolvePath(arg_1, rootDir, sourcePath, sizeof(sourcePath)) != 0) {
        return 2;
    }
    if (resolvePath(arg_2, rootDir, destPath, sizeof(destPath)) != 0) {
        return 3;
    }
    if (strcmp(sourcePath, destPath) == 0) {
        return 4;
    }

    // Ouvrir le fiochier source et le fichier destination
    FILE* source = fopen(sourcePath, "rb");
    FILE* dest = fopen(destPath, "wb");

    // Vérifier que l'ouverture a fonctionné
    if (source == NULL) {
        return 5;
    }
    if (dest == NULL) {
        return 5;
    }

    // Parcourir et copier les fichiers
    char buffer[4096];
    size_t n;
    int result = 0;
    while ((n = fread(buffer, 1, sizeof(buffer), source)) > 0) {
        if (fwrite(buffer, 1, n, dest) != n) {
            result = 2;
            break;
        }
    }

    // Fermer les fichiers
    fclose(source);
    fclose(dest);

    // Détruire la copie si incomplète
    if (result != 0) {
        remove(destPath);
    }

    return result;
}

int mv_command (const char* arg_1, const char* arg_2, const char* rootDir) {

    char sourcePath[256];
    char destPath[256];

    // Vérifier si les deux chemins sont valides et différents
    if (resolvePath(arg_1, rootDir, sourcePath, sizeof(sourcePath)) != 0) {
        return 2;
    }
    if (resolvePath(arg_2, rootDir, destPath, sizeof(destPath)) != 0) {
        return 3;
    }
    if (strcmp(sourcePath, destPath) == 0) {
        return 4;
    }

    // Ouvrir le fiochier source et le fichier destination
    FILE* source = fopen(sourcePath, "rb");
    FILE* dest = fopen(destPath, "wb");

    // Vérifier que l'ouverture a fonctionné
    if (source == NULL) {
        return 5;
    }
    if (dest == NULL) {
        return 5;
    }

    // Parcourir et copier les fichiers
    char buffer[4096];
    size_t n;
    int result = 0;
    while ((n = fread(buffer, 1, sizeof(buffer), source)) > 0) {
        if (fwrite(buffer, 1, n, dest) != n) {
            result = 2;
            break;
        }
    }

    // Fermer les fichiers
    fclose(source);
    fclose(dest);

    // Retirer l'original sauf si la copie est incomplète
    if (result != 0) {
        remove(destPath);
    } else {
        remove(sourcePath);
    }


    return result;
}

int rm_command (const char* arg_1, const char* arg_2, const char* rootDir) {

    // Vérifier qu'on est dans le dossier du projet et que le chemin est valide
    char fullPath[256];
    int status = resolvePath(arg_1, rootDir, fullPath, sizeof(fullPath));
    if (status != 0) {
        return status;
    }

    // Vérifier si on doit passer la confirmation
    char confirm[16]; 
    if (strcmp(arg_2, "-f") != 0) {
        printf("Confirmation de suppression du fichier \n");
        printf("y/yes = oui \n");
        printf("> ");
        fgets(confirm, sizeof(confirm), stdin);

        // Dégager le retour à la ligne
        confirm[strcspn(confirm, "\n")] = '\0';

        // Demander la confirmation
        if (strcmp(confirm, "yes") == 0 || strcmp(confirm, "y") == 0) {
            // Vérifier la suppression
            if (remove(fullPath) != 0) {
                return 2;
            }
        } else {
            return 4;
        }

    } else {
        // Vérifier la suppression
        if (remove(fullPath) != 0) {
            return 2;
        }
    }

    return 0;
}

int rmdir_command (const char* arg_1, const char* arg_2, const char* rootDir) {

    // Vérifier qu'on est dans le dossier du projet et que le chemin est valide
    char fullPath[256];
    int status = resolvePath(arg_1, rootDir, fullPath, sizeof(fullPath));
    if (status != 0) {
        return status;
    }

    // Vérifier si on doit passer la confirmation
    char confirm[16]; 
    if (strcmp(arg_2, "-f") != 0) {
        printf("Confirmation de suppression du dossier \n");
        printf("y/yes = oui \n");
        printf("> ");
        fgets(confirm, sizeof(confirm), stdin);

        // Dégager le retour à la ligne
        confirm[strcspn(confirm, "\n")] = '\0';

        // Demander la confirmation
        if (strcmp(confirm, "yes") == 0 || strcmp(confirm, "y") == 0) {
            // Vérifier la suppression
            if (rmdir(fullPath) != 0) {
                return 2;
            }
        } else {
            return 4;
        }

    } else {
        // Vérifier la suppression
        if (rmdir(fullPath) != 0) {
            return 2;
        }
    }

    return 0;
}

int cat_command (const char* arg_1, const char* arg_2, const char* rootDir) {

    // Vérifier qu'on est dans le dossier du projet et que le chemin est valide
    char fullPath[256];
    int status = resolvePath(arg_1, rootDir, fullPath, sizeof(fullPath));
    if (status != 0) {
        return status;
    }

    // Ouvrir le fichier sélectionné 
    FILE* source = fopen(fullPath, "rb");
    if (source == NULL) {
        return 4;
    }

    // Vérifier et ramener la limite au maximum possible
    char* endptr;
    long limit = CAT_DEFAULT_LIMIT;
    if (arg_2 != NULL && arg_2[0] != '\0') {
        limit = strtol(arg_2, &endptr, 10);
        if (*endptr != '\0') {
            fclose(source);
            return 1;
        }
    }
    if (limit > CAT_MAX_LIMIT) {
        limit = CAT_MAX_LIMIT;
    } else if (limit < 1) {
        return 1;
    }

    // Afficher le contenu du fichier
    char line[256];
    long total = 0;
    while (total < limit && fgets(line, sizeof(line), source) != NULL) {
        long len = (long)strlen(line);

        // Tronquer le dernier morceau pour ne pas dépasser la limite
        if (total + len > limit) {
            len = limit - total;
            line[len] = '\0';
        }

        printf("%s", line);
        total += len;
    }
    printf("\n");

    // Fermer le fichier
    fclose(source);

    return 0;
}