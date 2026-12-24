#include <string.h>
#include <direct.h>
#include <stdlib.h>
#include <stdio.h>
#include "commands.h"
#include "tools.h"

// Codes de retour : 0 = ok, 1 = argument absent, 2 = erreur système / introuvable, 3 = hors du dossier racine
int fCdCommand (const char* sArg1, const char* sRootDir) {

    if (sArg1 == NULL || sArg1[0] == '\0') {
        return 1;
    }

    // Mémoriser l'emplacement actuel pour pouvoir revenir en arrière
    char sPreviousDir[256];
    if (_getcwd(sPreviousDir, sizeof(sPreviousDir)) == NULL) {
        return 2;
    }

    // _chdir échoue si le dossier n'existe pas (ou n'est pas un dossier)
    if (_chdir(sArg1) != 0) {
        return 2;
    }

    // Vérifier que l'on est toujours dans le dossier racine
    char sNewDir[256];
    if (_getcwd(sNewDir, sizeof(sNewDir)) == NULL || !fIsInsideRoot(sNewDir, sRootDir)) {
        _chdir(sPreviousDir);
        return 3;
    }

    return 0;
}

int fMkdirCommand (const char* sArg1, const char* sRootDir) {

    // Vérifier qu'on est dans le dossier du projet et que le chemin est valide
    char sFullPath[256];
    int iStatus = fResolvePath(sArg1, sRootDir, sFullPath, sizeof(sFullPath));
    if (iStatus != 0) {
        return iStatus;
    }

    // Appeler la fonction mkdir 
    if (_mkdir(sFullPath) != 0) {
        return 2;
    }

    return 0;
}

int fTouchCommand (const char* sArg1, const char* sRootDir) {

    // Vérifier qu'on est dans le dossier du projet et que le chemin est valide
    char sFullPath[256];
    int iStatus = fResolvePath(sArg1, sRootDir, sFullPath, sizeof(sFullPath));
    if (iStatus != 0) {
        return iStatus;
    }

    // Créer le fichier s'il n'existe pas déjà
    FILE* pfFile = fopen(sFullPath, "a");
    if (pfFile == NULL) {
        return 2;
    }
    fclose(pfFile);

    return 0;
}

int fCpCommand (const char* sArg1, const char* sArg2, const char* sRootDir) {

    char sSourcePath[256];
    char sDestPath[256];

    // Vérifier si les deux chemins sont valides et différents
    if (fResolvePath(sArg1, sRootDir, sSourcePath, sizeof(sSourcePath)) != 0) {
        return 2;
    }
    if (fResolvePath(sArg2, sRootDir, sDestPath, sizeof(sDestPath)) != 0) {
        return 3;
    }
    if (_stricmp(sSourcePath, sDestPath) == 0) { // Windows ignore la casse
        return 4;
    }

    // Ouvrir la source en premier : "wb" vide la destination dès l'ouverture
    FILE* pfSource = fopen(sSourcePath, "rb");
    if (pfSource == NULL) {
        return 5;
    }
    FILE* pfDest = fopen(sDestPath, "wb");
    if (pfDest == NULL) {
        fclose(pfSource);
        return 5;
    }

    // Parcourir et copier les fichiers
    char sBuffer[4096];
    size_t uiReadCount;
    int iResult = 0;
    while ((uiReadCount = fread(sBuffer, 1, sizeof(sBuffer), pfSource)) > 0) {
        if (fwrite(sBuffer, 1, uiReadCount, pfDest) != uiReadCount) {
            iResult = 2;
            break;
        }
    }

    // Fermer les fichiers
    fclose(pfSource);
    fclose(pfDest);

    // Détruire la copie si incomplète
    if (iResult != 0) {
        remove(sDestPath);
    }

    return iResult;
}

int fMvCommand (const char* sArg1, const char* sArg2, const char* sRootDir) {

    char sSourcePath[256];
    char sDestPath[256];

    // Vérifier si les deux chemins sont valides et différents
    if (fResolvePath(sArg1, sRootDir, sSourcePath, sizeof(sSourcePath)) != 0) {
        return 2;
    }
    if (fResolvePath(sArg2, sRootDir, sDestPath, sizeof(sDestPath)) != 0) {
        return 3;
    }
    if (_stricmp(sSourcePath, sDestPath) == 0) { // Windows ignore la casse
        return 4;
    }

    // Ouvrir la source en premier : "wb" vide la destination dès l'ouverture
    FILE* pfSource = fopen(sSourcePath, "rb");
    if (pfSource == NULL) {
        return 5;
    }
    FILE* pfDest = fopen(sDestPath, "wb");
    if (pfDest == NULL) {
        fclose(pfSource);
        return 5;
    }

    // Parcourir et copier les fichiers
    char sBuffer[4096];
    size_t uiReadCount;
    int iResult = 0;
    while ((uiReadCount = fread(sBuffer, 1, sizeof(sBuffer), pfSource)) > 0) {
        if (fwrite(sBuffer, 1, uiReadCount, pfDest) != uiReadCount) {
            iResult = 2;
            break;
        }
    }

    // Fermer les fichiers
    fclose(pfSource);
    fclose(pfDest);

    // Retirer l'original sauf si la copie est incomplète
    if (iResult != 0) {
        remove(sDestPath);
    } else {
        remove(sSourcePath);
    }


    return iResult;
}

int fRmCommand (const char* sArg1, const char* sArg2, const char* sRootDir) {

    // Vérifier qu'on est dans le dossier du projet et que le chemin est valide
    char sFullPath[256];
    int iStatus = fResolvePath(sArg1, sRootDir, sFullPath, sizeof(sFullPath));
    if (iStatus != 0) {
        return iStatus;
    }

    // Vérifier si on doit passer la confirmation
    char sConfirm[16]; 
    if (strcmp(sArg2, "-f") != 0) {
        printf("Confirmation de suppression du fichier \n");
        printf("y/yes = oui \n");
        printf("> ");
        fgets(sConfirm, sizeof(sConfirm), stdin);

        // Dégager le retour à la ligne
        sConfirm[strcspn(sConfirm, "\n")] = '\0';

        // Demander la confirmation
        if (strcmp(sConfirm, "yes") == 0 || strcmp(sConfirm, "y") == 0) {
            // Vérifier la suppression
            if (remove(sFullPath) != 0) {
                return 2;
            }
        } else {
            return 4;
        }

    } else {
        // Vérifier la suppression
        if (remove(sFullPath) != 0) {
            return 2;
        }
    }

    return 0;
}

int fRmdirCommand (const char* sArg1, const char* sArg2, const char* sRootDir) {

    // Vérifier qu'on est dans le dossier du projet et que le chemin est valide
    char sFullPath[256];
    int iStatus = fResolvePath(sArg1, sRootDir, sFullPath, sizeof(sFullPath));
    if (iStatus != 0) {
        return iStatus;
    }

    // Vérifier si on doit passer la confirmation
    char sConfirm[16]; 
    if (strcmp(sArg2, "-f") != 0) {
        printf("Confirmation de suppression du dossier \n");
        printf("y/yes = oui \n");
        printf("> ");
        fgets(sConfirm, sizeof(sConfirm), stdin);

        // Dégager le retour à la ligne
        sConfirm[strcspn(sConfirm, "\n")] = '\0';

        // Demander la confirmation
        if (strcmp(sConfirm, "yes") == 0 || strcmp(sConfirm, "y") == 0) {
            // Vérifier la suppression
            if (rmdir(sFullPath) != 0) {
                return 2;
            }
        } else {
            return 4;
        }

    } else {
        // Vérifier la suppression
        if (rmdir(sFullPath) != 0) {
            return 2;
        }
    }

    return 0;
}

int fCatCommand (const char* sArg1, const char* sArg2, const char* sRootDir) {

    // Vérifier qu'on est dans le dossier du projet et que le chemin est valide
    char sFullPath[256];
    int iStatus = fResolvePath(sArg1, sRootDir, sFullPath, sizeof(sFullPath));
    if (iStatus != 0) {
        return iStatus;
    }

    // Ouvrir le fichier sélectionné 
    FILE* pfSource = fopen(sFullPath, "rb");
    if (pfSource == NULL) {
        return 4;
    }

    // Vérifier et ramener la limite au maximum possible
    char* sEndPtr;
    long lLimit = I_CAT_DEFAULT_LIMIT;
    if (sArg2 != NULL && sArg2[0] != '\0') {
        lLimit = strtol(sArg2, &sEndPtr, 10);
        if (*sEndPtr != '\0') {
            fclose(pfSource);
            return 1;
        }
    }
    if (lLimit > I_CAT_MAX_LIMIT) {
        lLimit = I_CAT_MAX_LIMIT;
    } else if (lLimit < 1) {
        return 1;
    }

    // Afficher le contenu du fichier
    char sLine[256];
    long lTotal = 0;
    while (lTotal < lLimit && fgets(sLine, sizeof(sLine), pfSource) != NULL) {
        long lLength = (long)strlen(sLine);

        // Tronquer le dernier morceau pour ne pas dépasser la limite
        if (lTotal + lLength > lLimit) {
            lLength = lLimit - lTotal;
            sLine[lLength] = '\0';
        }

        printf("%s", sLine);
        lTotal += lLength;
    }
    printf("\n");

    // Fermer le fichier
    fclose(pfSource);

    return 0;
}

int fHelpCommand() {

    printf("Commandes disponibles : \n");
    printf("* cd -> se déplacer dans un dossier \n");
    printf("* - arg1 [chemin/..] -> dossier vers lequel se déplacer \n");
    printf("* \n");

    printf("* mkdir -> créer un dossier \n");
    printf("* - arg1 [chemin/nom] -> nom/chemin du dossier à créer \n");
    printf("* \n");

    printf("* touch -> créer un fichier \n");
    printf("* - arg1 [chemin/nom] -> nom/chemin du fichier à créer \n");
    printf("* \n");

    printf("* cp -> copier un fichier \n");
    printf("* - arg1 [chemin source] -> chemin du fichier à copier \n");
    printf("* - arg2 [chemin destination] -> chemin de la destination \n");
    printf("* \n"); 

    printf("* mv -> déplacer un fichier \n");
    printf("* - arg1 [chemin source] -> chemin du fichier à déplacer \n");
    printf("* - arg2 [chemin destination] -> chemin de la destination \n");
    printf("* \n"); 

    printf("* rm -> supprimer un fichier \n");
    printf("* - arg1 [chemin] -> chemin du fichier à supprimer \n");
    printf("* - arg2 [-f (facultatif)] -> passer outre la confirmation \n");
    printf("* \n"); 

    printf("* rmdir -> supprimer un dossier \n");
    printf("* - arg1 [chemin] -> chemin du dossier à supprimer \n");
    printf("* - arg2 [-f (facultatif)] -> passer outre la confirmation \n");
    printf("* \n"); 

    printf("* cat -> afficher un fichier \n");
    printf("* - arg1 [chemin] -> chemin du fichier à afficher \n");
    printf("* - arg2 [1-8192 (facultatif)] -> nombre max de caractères a afficher \n");
    printf("* \n"); 

    printf("* help -> afficher l'aide des commandes \n");
    printf("* \n"); 

    return 0;
}