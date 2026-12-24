#ifndef MAIN
#define MAIN

// Taille des tampons de saisie 
#define I_INPUT_SIZE 255

extern char sRootDir[256];

/*
 * Fonction qui permet de calculer la longueur d'une chaîne
 *
 * sString (char*): chaîne à mesurer
 *
 * sortie: (int) le nombre de caractères
 */
int fStringLength(char* sString);

/*
 * Fonction qui permet de découper la saisie en une commande et ses arguments
 *
 * sUserInput (char*): ligne saisie par l'utilisateur
 * sDestCommandName (char*): reçoit le nom de la commande
 * sDestArg1 (char*): reçoit le premier argument
 * sDestArg2 (char*): reçoit le deuxième argument
 * sDestArg3 (char*): reçoit le troisième argument
 *
 * sortie: (int) 0 si ok, 1 si trop d'arguments
 */
int fSliceInput(char* sUserInput, char* sDestCommandName, char* sDestArg1, char* sDestArg2, char* sDestArg3);

/*
 * Fonction qui permet de lire une commande puis de l'exécuter
 *
 * sUserInput (char*): ligne saisie par l'utilisateur
 * sDestCommandName (char*): reçoit le nom de la commande
 * sDestArg1 (char*): reçoit le premier argument
 * sDestArg2 (char*): reçoit le deuxième argument
 * sDestArg3 (char*): reçoit le troisième argument
 *
 * sortie: (int) 1 pour arrêter le programme, 0 pour continuer
 */
int fGetAndExecuteCommand(char* sUserInput, char* sDestCommandName, char* sDestArg1, char* sDestArg2, char* sDestArg3);

/*
 * Fonction principale qui permet de définir la racine et de lancer la boucle de commandes
 *
 * sortie: (int) 0 si ok, 1 si le dossier de travail est introuvable
 */
int main();

#endif