#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <direct.h>
#include "main.h"
#include "commands.h"

// Variables globales
char sRootDir[256] = "";

int fStringLength(char* sString) {

    // Récupérer la longueur d'une chaîne
    int iIndex = 0;
    while (sString[iIndex] != '\0') {
        iIndex++;
    }

    return iIndex;
}

int fSliceInput(char* sUserInput, char* sDestCommandName, char* sDestArg1, char* sDestArg2, char* sDestArg3) {

    // Réinitialiser les tampons 
    memset(sDestCommandName, 0, I_INPUT_SIZE);
    memset(sDestArg1, 0, I_INPUT_SIZE);
    memset(sDestArg2, 0, I_INPUT_SIZE);
    memset(sDestArg3, 0, I_INPUT_SIZE);

    // On parcours l'entrée de l'utilisateur
    int iCurrentArg = 0;
    int iCharIndex = 0;
    for (int iIndex = 0; iIndex < fStringLength(sUserInput); iIndex++) {

        // Si on recontre un espace on passe à l'argument à remplir suivant
        if (sUserInput[iIndex] == ' ') {
            iCharIndex = 0;
            iCurrentArg++;
            continue;
        };

        // Remplir l'argument actuel, via pointeur
        switch (iCurrentArg) {
            case 0 : 
                sDestCommandName[iCharIndex] = sUserInput[iIndex];
                break;
            case 1 : 
                sDestArg1[iCharIndex] = sUserInput[iIndex];
                break;
            case 2 : 
                sDestArg2[iCharIndex] = sUserInput[iIndex];
                break;
            case 3 : 
                sDestArg3[iCharIndex] = sUserInput[iIndex];
                break;
            default : 
                printf("Erreur : argument non valide \n");
                return 1;
        }

        iCharIndex++;
    }

    return 0;
}

// Récupérer l'input de l'utilisateur puis identifier et router vers la commande
int fGetAndExecuteCommand(char* sUserInput, char* sDestCommandName, char* sDestArg1, char* sDestArg2, char* sDestArg3) {

    
    // Afficher l'emplacement actuel relatif à la racine
    char sCurrentDir[256];
    if (_getcwd(sCurrentDir, sizeof(sCurrentDir)) == NULL) {
        return 1;
    }
    const char* sRelativeDir = sCurrentDir + strlen(sRootDir);

    // Obtenir la commande
    printf("%s> ", sRelativeDir[0] == '\0' ? "\\" : sRelativeDir);
    if (fgets(sUserInput, I_INPUT_SIZE, stdin) == NULL) {
        return 1;
    }
    sUserInput[strcspn(sUserInput, "\n")] = '\0'; // retirer le retour à la ligne
    printf("\n");

    // Découper la commande pour récupérer les arguments
    fSliceInput(sUserInput, sDestCommandName, sDestArg1, sDestArg2, sDestArg3);

    // Malheureusement le switch ne fonctionne pas pour comparer les chaînes de caractères donc j'ai du faire le mur de if-else
    if (strcmp(sDestCommandName, "exit") == 0) {
        printf("Bye \n");
        return 1;

    } else if (strcmp(sDestCommandName, S_CD_COMMAND_ID) == 0) {
        switch (fCdCommand(sDestArg1, sRootDir)) {
            case 0 : break;
            case 1 : printf("Erreur : argument invalide \n"); break;
            case 2 : printf("Erreur : dossier introuvable \n"); break;
            case 3 : printf("Erreur : impossible de sortir du dossier du projet \n"); break;
        }
    
    } else if (strcmp(sDestCommandName, S_MKDIR_COMMAND_ID) == 0) {
        switch (fMkdirCommand(sDestArg1, sRootDir)) {
            case 0 : break;
            case 1 : printf("Erreur : argument invalide \n"); break;
            case 2 : printf("Erreur : échec de la création du dossier \n"); break;
            case 3 : printf("Erreur : impossible de sortir du dossier du projet \n"); break;
        }

    } else if (strcmp(sDestCommandName, S_TOUCH_COMMAND_ID) == 0) {
        switch (fTouchCommand(sDestArg1, sRootDir)) {
            case 0 : break;
            case 1 : printf("Erreur : argument invalide \n"); break;
            case 2 : printf("Erreur : échec de la création du fichier \n"); break;
            case 3 : printf("Erreur : impossible de sortir du dossier du projet \n"); break;
        }

    } else if (strcmp(sDestCommandName, S_CP_COMMAND_ID) == 0) {
        switch (fCpCommand(sDestArg1, sDestArg2, sRootDir)) {
            case 0 : break;
            case 1 : printf("Erreur : argument invalide \n"); break;
            case 2 : printf("Erreur : chemin du fichier source invalide \n"); break;
            case 3 : printf("Erreur : chemin du fichier de destination invalide \n"); break;
            case 4 : printf("Erreur : veuillez choisir des fichiers différents \n"); break;
            case 5 : printf("Erreur : échec de la copie du fichier \n"); break;
        }

    } else if (strcmp(sDestCommandName, S_MV_COMMAND_ID) == 0) {
        switch (fMvCommand(sDestArg1, sDestArg2, sRootDir)) {
            case 0 : break;
            case 1 : printf("Erreur : argument invalide \n"); break;
            case 2 : printf("Erreur : chemin du fichier source invalide \n"); break;
            case 3 : printf("Erreur : chemin du fichier de destination invalide \n"); break;
            case 4 : printf("Erreur : veuillez choisir des fichiers différents \n"); break;
            case 5 : printf("Erreur : échec du déplacement du fichier \n"); break;
        }

    } else if (strcmp(sDestCommandName, S_RM_COMMAND_ID) == 0) {
        switch (fRmCommand(sDestArg1, sDestArg2, sRootDir)) {
            case 0 : break;
            case 1 : printf("Erreur : argument invalide \n"); break;
            case 2 : printf("Erreur : chemin invalide \n"); break;
            case 3 : printf("Erreur : impossible de sortir du dossier du projet \n"); break;
            case 4 : printf("Confirmation refusée \n"); break;
        }

    } else if (strcmp(sDestCommandName, S_RMDIR_COMMAND_ID) == 0) {
        switch (fRmdirCommand(sDestArg1, sDestArg2, sRootDir)) {
            case 0 : break;
            case 1 : printf("Erreur : argument invalide \n"); break;
            case 2 : printf("Erreur : chemin invalide \n"); break;
            case 3 : printf("Erreur : impossible de sortir du dossier du projet \n"); break;
            case 4 : printf("Confirmation refusée \n"); break;
        }

    } else if (strcmp(sDestCommandName, S_CAT_COMMAND_ID) == 0) {
        switch (fCatCommand(sDestArg1, sDestArg2, sRootDir)) {
            case 0 : break;
            case 1 : printf("Erreur : argument invalide \n"); break;
            case 2 : printf("Erreur : chemin invalide \n"); break;
            case 3 : printf("Erreur : impossible de sortir du dossier du projet \n"); break;
            case 4 : printf("Erreur : échec de l'ouverture du fichier \n"); break;
        }

    } else if (strcmp(sDestCommandName, S_HELP_COMMAND_ID) == 0) {
        switch (fHelpCommand()) {
            case 0 : break;
        }

    } 

    return 0;
}

int main() {
    // Définir le dossier dans lequel le programme est lancé comme la racine
    if (_getcwd(sRootDir, sizeof(sRootDir)) == NULL) {
        printf("Erreur : impossible de déterminer le dossier de travail \n");
        return 1;
    }

    // Initialiser la chaîne qui stocke l'entrée de l'utilisateur
    char sUserInput[I_INPUT_SIZE];

    // Initialiser les chaînes qui servent à stocker les arguments et la commande demandée
    char sChosenCommand[I_INPUT_SIZE] = "";
    char sChosenArg1[I_INPUT_SIZE] = "";
    char sChosenArg2[I_INPUT_SIZE] = "";
    char sChosenArg3[I_INPUT_SIZE] = "";

    do {
        printf("----------------------------\n");
    } while (fGetAndExecuteCommand(sUserInput, sChosenCommand, sChosenArg1, sChosenArg2, sChosenArg3) != 1);

    return 0;
}
