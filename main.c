#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "main.h"
#include "commands.h"

// Variables globales
char currentFile[] = "fileTest";

int stringLength(char* string) {

    // Récupérer la longueur d'une chaîne
    int i = 0;
    while (string[i] != '\0') {
        i++;
    }

    return i;
}

int sliceInput(char* userInput, char* destCommandName, char* destArg_1, char* destArg_2, char* destArg_3) {

    // On parcours l'entrée de l'utilisateur
    int currentArg = 0;
    int j = 0;
    for (int i = 0; i < stringLength(userInput); i++) {

        // Si on recontre un espace, on passe à l'argument à remplir suivant
        if (userInput[i] == ' ') {

            // Gérer le cas où un espace est présent à la fin de l'entrée
            if (i == (stringLength(userInput) - 2)) {
                return 0;
            }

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

    // Obtenir la commande
    printf("%s> ", currentFile);
    fgets(userInput, (8 * 255), stdin);
    printf("\n");

    // Découper la commande pour récupérer les arguments
    sliceInput(userInput, destCommandName, destArg_1, destArg_2, destArg_3);

    printf("Commande choisie : %s\n", destCommandName);
    printf("Argument 1 choisi : %s\n", destArg_1);
    printf("Argument 2 choisi : %s\n", destArg_2);
    printf("Argument 3 choisi : %s\n", destArg_3);

    // Malheureusement le switch ne fonctionne pas pour comparer les chaînes de caractères donc j'ai du faire le mur de if-else
    if (strcmp(destCommandName, "exit") == 1) {
        printf("Bye \n");
        return 1;

    } else if (strcmp(destCommandName, "cd") == 1) {
        if (cd_command(destArg_1, currentFile) != 0) {
            printf("Erreur lors de l'exécution de la commande \'cd\'");
        }
    }

    return 0;
}

int main() {
    printf("Hello world\n");

    // Initialiser la chaîne qui stocke l'entrée de l'utilisateur
    char userInput[255]; 

    // Initialiser les chaînes qui servent à stocker les arguments et la commande demandée
    char choosenCommand[255] = "";
    char choosenArg_1[255] = "";
    char choosenArg_2[255] = "";
    char choosenArg_3[255] = "";

    do {
        printf("----------------------------\n");
    } while (getAndExecuteCommand(userInput, choosenCommand, choosenArg_1, choosenArg_2, choosenArg_3) != 1);

    return 0;
}
