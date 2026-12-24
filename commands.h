#ifndef COMMANDS
#define COMMANDS

#define I_CAT_DEFAULT_LIMIT 512
#define I_CAT_MAX_LIMIT 8192

#define S_CD_COMMAND_ID "cd"
#define S_MKDIR_COMMAND_ID "mkdir"
#define S_TOUCH_COMMAND_ID "touch"
#define S_CP_COMMAND_ID "cp"
#define S_MV_COMMAND_ID "mv"
#define S_RM_COMMAND_ID "rm"
#define S_RMDIR_COMMAND_ID "rmdir"
#define S_CAT_COMMAND_ID "cat"
#define S_HELP_COMMAND_ID "help"

/*
 * Fonction qui permet de changer de dossier
 *
 * sArg1 (const char*): dossier de destination
 * sRootDir (const char*): dossier racine à ne pas quitter
 *
 * sortie: (int) 0 si ok, 1 si argument absent, 2 si dossier introuvable, 3 si hors du dossier racine
 */
int fCdCommand (const char* sArg1, const char* sRootDir);

/*
 * Fonction qui permet de créer un dossier
 *
 * sArg1 (const char*): chemin du dossier à créer
 * sRootDir (const char*): dossier racine à ne pas quitter
 *
 * sortie: (int) 0 si ok, 1 si argument absent, 2 si échec de la création, 3 si hors du dossier racine
 */
int fMkdirCommand (const char* sArg1, const char* sRootDir);

/*
 * Fonction qui permet de créer un fichier vide s'il n'existe pas
 *
 * sArg1 (const char*): chemin du fichier
 * sRootDir (const char*): dossier racine à ne pas quitter
 *
 * sortie: (int) 0 si ok, 1 si argument absent, 2 si échec de la création, 3 si hors du dossier racine
 */
int fTouchCommand (const char* sArg1, const char* sRootDir);

/*
 * Fonction qui permet de copier un fichier
 *
 * sArg1 (const char*): chemin du fichier source
 * sArg2 (const char*): chemin du fichier de destination
 * sRootDir (const char*): dossier racine à ne pas quitter
 *
 * sortie: (int) 0 si ok, 2 si source invalide ou écriture incomplète, 3 si destination invalide, 4 si chemins identiques, 5 si ouverture impossible
 */
int fCpCommand (const char* sArg1, const char* sArg2, const char* sRootDir);

/*
 * Fonction qui permet de déplacer un fichier
 *
 * sArg1 (const char*): chemin du fichier source
 * sArg2 (const char*): chemin du fichier de destination
 * sRootDir (const char*): dossier racine à ne pas quitter
 *
 * sortie: (int) 0 si ok, 2 si source invalide ou écriture incomplète, 3 si destination invalide, 4 si chemins identiques, 5 si ouverture impossible
 */
int fMvCommand (const char* sArg1, const char* sArg2, const char* sRootDir);

/*
 * Fonction qui permet de supprimer un fichier
 *
 * sArg1 (const char*): chemin du fichier
 * sArg2 (const char*): "-f" pour ne pas demander de confirmation
 * sRootDir (const char*): dossier racine à ne pas quitter
 *
 * sortie: (int) 0 si ok, 1 si argument absent, 2 si échec de la suppression, 3 si hors du dossier racine, 4 si refusé
 */
int fRmCommand (const char* sArg1, const char* sArg2, const char* sRootDir);

/*
 * Fonction qui permet de supprimer un dossier vide
 *
 * sArg1 (const char*): chemin du dossier
 * sArg2 (const char*): "-f" pour ne pas demander de confirmation
 * sRootDir (const char*): dossier racine à ne pas quitter
 *
 * sortie: (int) 0 si ok, 1 si argument absent, 2 si échec de la suppression, 3 si hors du dossier racine, 4 si refusé
 */
int fRmdirCommand (const char* sArg1, const char* sArg2, const char* sRootDir);

/*
 * Fonction qui permet d'afficher le contenu d'un fichier
 *
 * sArg1 (const char*): chemin du fichier
 * sArg2 (const char*): nombre maximum de caractères (optionnel)
 * sRootDir (const char*): dossier racine à ne pas quitter
 *
 * sortie: (int) 0 si ok, 1 si argument invalide, 2 si chemin invalide, 3 si hors du dossier racine, 4 si ouverture impossible
 */
int fCatCommand (const char* sArg1, const char* sArg2, const char* sRootDir);

/*
 * Fonction qui permet d'afficher les différentes commandes et leur utilisation
 *
 * sArg1 (const char*): nom de la commande (optionel)
 *
 * sortie: (int) 0 si ok
 */
int fHelpCommand();

#endif
