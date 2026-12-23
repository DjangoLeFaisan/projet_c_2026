#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <direct.h>
#include "main.h"
#include "commands.h"

// Variables globales
char rootDir[256] = "";

// Taille des tampons de saisie 
#define INPUT_SIZE 255

int stringLength(char* string) {

    // Récupérer la longueur d'une chaîne
    int i = 0;
    while (string[i] != '\0') {
        i++;
    }

    return i;
}

int sliceInput(char* userInput, char* destCommandName, char* destArg_1, char* destArg_2, char* destArg_3) {

    // Réinitialiser les tampons 
    memset(destCommandName, 0, INPUT_SIZE);
    memset(destArg_1, 0, INPUT_SIZE);
    memset(destArg_2, 0, INPUT_SIZE);
    memset(destArg_3, 0, INPUT_SIZE);

    // On parcours l'entrée de l'utilisateur
    int currentArg = 0;
    int j = 0;
    for (int i = 0; i < stringLength(userInput); i++) {

        // Si on recontre un espace on passe à l'argument à remplir suivant
        if (userInput[i] == ' ') {
            j = 0;
            currentArg++;
            continue;
        };

        // Remplir l'argument actuel, via pointeur
        switch (currentArg) {
            case 0 : 
                destCommandName[j] = userInput[i];
                break;
            case 1 : 
                destArg_1[j] = userInput[i];
                break;
            case 2 : 
                destArg_2[j] = userInput[i];
                break;
            case 3 : 
                destArg_3[j] = userInput[i];
                break;
            default : 
                printf("Erreur : argument non valide \n");
                return 1;
        }

        j++;
    }

    return 0;
}

// Récupérer l'input de l'utilisateur puis identifier et router vers la commande
int getAndExecuteCommand(char* userInput, char* destCommandName, char* destArg_1, char* destArg_2, char* destArg_3) {

    
    // Afficher l'emplacement actuel relatif à la racine
    char currentDir[256];
    if (_getcwd(currentDir, sizeof(currentDir)) == NULL) {
        return 1;
    }
    const char* relativeDir = currentDir + strlen(rootDir);

    // Obtenir la commande
    printf("%s> ", relativeDir[0] == '\0' ? "\\" : relativeDir);
    if (fgets(userInput, INPUT_SIZE, stdin) == NULL) {
        return 1;
    }
    userInput[strcspn(userInput, "\n")] = '\0'; // retirer le retour à la ligne
    printf("\n");

    // Découper la commande pour récupérer les arguments
    sliceInput(userInput, destCommandName, destArg_1, destArg_2, destArg_3);

    // Temporaire
    printf("Commande choisie : %s\n", destCommandName);
    printf("Argument 1 choisi : %s\n", destArg_1);
    printf("Argument 2 choisi : %s\n", destArg_2);
    printf("Argument 3 choisi : %s\n", destArg_3);

    // Malheureusement le switch ne fonctionne pas pour comparer les chaînes de caractères donc j'ai du faire le mur de if-else
    if (strcmp(destCommandName, "exit") == 0) {
        printf("Bye \n");
        return 1;

    } else if (strcmp(destCommandName, "cd") == 0) {
        switch (cd_command(destArg_1, rootDir)) {
            case 0 : break;
            case 1 : printf("Erreur : argument invalide \n"); break;
            case 2 : printf("Erreur : dossier introuvable \n"); break;
            case 3 : printf("Erreur : impossible de sortir du dossier du projet \n"); break;
        }
    
    } else if (strcmp(destCommandName, "mkdir") == 0) {
        switch (mkdir_command(destArg_1, rootDir)) {
            case 0 : break;
            case 1 : printf("Erreur : argument invalide \n"); break;
            case 2 : printf("Erreur : échec de la création du dossier \n"); break;
            case 3 : printf("Erreur : impossible de sortir du dossier du projet \n"); break;
        }

    } else if (strcmp(destCommandName, "touch") == 0) {
        switch (touch_command(destArg_1, rootDir)) {
            case 0 : break;
            case 1 : printf("Erreur : argument invalide \n"); break;
            case 2 : printf("Erreur : échec de la création du fichier \n"); break;
            case 3 : printf("Erreur : impossible de sortir du dossier du projet \n"); break;
        }

    } else if (strcmp(destCommandName, "cp") == 0) {
        switch (cp_command(destArg_1, destArg_2, rootDir)) {
            case 0 : break;
            case 1 : printf("Erreur : argument invalide \n"); break;
            case 2 : printf("Erreur : chemin du fichier source invalide \n"); break;
            case 3 : printf("Erreur : chemin du fichier de destination invalide \n"); break;
            case 4 : printf("Erreur : veuillez choisir des fichiers différents \n"); break;
            case 5 : printf("Erreur : échec de la copie du fichier \n"); break;
        }

    } else if (strcmp(destCommandName, "mv") == 0) {
        switch (mv_command(destArg_1, destArg_2, rootDir)) {
            case 0 : break;
            case 1 : printf("Erreur : argument invalide \n"); break;
            case 2 : printf("Erreur : chemin du fichier source invalide \n"); break;
            case 3 : printf("Erreur : chemin du fichier de destination invalide \n"); break;
            case 4 : printf("Erreur : veuillez choisir des fichiers différents \n"); break;
            case 5 : printf("Erreur : échec du déplacement du fichier \n"); break;
        }

    } else if (strcmp(destCommandName, "rm") == 0) {
        switch (rm_command(destArg_1, destArg_2, rootDir)) {
            case 0 : break;
            case 1 : printf("Erreur : argument invalide \n"); break;
            case 2 : printf("Erreur : chemin invalide \n"); break;
            case 3 : printf("Erreur : impossible de sortir du dossier du projet \n"); break;
            case 4 : printf("Confirmation refusée \n"); break;
        }

    } else if (strcmp(destCommandName, "rmdir") == 0) {
        switch (rmdir_command(destArg_1, destArg_2, rootDir)) {
            case 0 : break;
            case 1 : printf("Erreur : argument invalide \n"); break;
            case 2 : printf("Erreur : chemin invalide \n"); break;
            case 3 : printf("Erreur : impossible de sortir du dossier du projet \n"); break;
            case 4 : printf("Confirmation refusée \n"); break;
        }

    } else if (strcmp(destCommandName, "cat") == 0) {
        switch (cat_command(destArg_1, destArg_2, rootDir)) {
            case 0 : break;
            case 1 : printf("Erreur : argument invalide \n"); break;
            case 2 : printf("Erreur : chemin invalide \n"); break;
            case 3 : printf("Erreur : impossible de sortir du dossier du projet \n"); break;
            case 4 : printf("Erreur : échec de l'ouverture du fichier \n"); break;
        }

    } 

    return 0;
}

int main() {
    printf("Hello world\n");

    // Définir le dossier dans lequel le programme est lancé comme la racine
    if (_getcwd(rootDir, sizeof(rootDir)) == NULL) {
        printf("Erreur : impossible de déterminer le dossier de travail \n");
        return 1;
    }

    // Initialiser la chaîne qui stocke l'entrée de l'utilisateur
    char userInput[INPUT_SIZE];

    // Initialiser les chaînes qui servent à stocker les arguments et la commande demandée
    char choosenCommand[INPUT_SIZE] = "";
    char choosenArg_1[INPUT_SIZE] = "";
    char choosenArg_2[INPUT_SIZE] = "";
    char choosenArg_3[INPUT_SIZE] = "";

    do {
        printf("----------------------------\n");
    } while (getAndExecuteCommand(userInput, choosenCommand, choosenArg_1, choosenArg_2, choosenArg_3) != 1);

    return 0;
}
