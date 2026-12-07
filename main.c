#include <stdio.h>
#include <stdlib.h>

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

int main() {
    printf("Hello world\n");

    // Initialiser la chaîne qui stocke l'entrée de l'utilisateur
    char userInput[255]; 

    // Initialiser les chaînes qui servent à stocker les arguments et la commande demandée
    char choosenCommand[255] = "";
    char choosenArg_1[255] = "";
    char choosenArg_2[255] = "";
    char choosenArg_3[255] = "";

    // Tests
    printf("Entrez une commande \n");
    printf("> ");
    fgets(userInput, sizeof userInput, stdin);
    printf("Vous avez choisi la commande %s \n", userInput);

    if (sliceInput(userInput, choosenCommand, choosenArg_1, choosenArg_2, choosenArg_3) == 0) {
        printf("Commande choisie : %s\n", choosenCommand);
        printf("Argument 1 choisi : %s\n", choosenArg_1);
        printf("Argument 2 choisi : %s\n", choosenArg_2);
        printf("Argument 3 choisi : %s\n", choosenArg_3);
    } else {
        printf("Erreur lors du sliceInput \n");
    }




    return 0;
}
