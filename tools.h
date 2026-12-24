#ifndef TOOLS
#define TOOLS

#include <stddef.h>

/*
 * Fonction qui permet de vérifier qu'un chemin est dans le dossier racine
 *
 * sPath (const char*): chemin absolu à vérifier
 * sRootDir (const char*): dossier racine à ne pas quitter
 *
 * sortie: (int) 1 si dans la racine, 0 sinon
 */
int fIsInsideRoot(const char* sPath, const char* sRootDir);

/*
 * Fonction qui permet d'obtenir un chemin absolu et de vérifier qu'il est dans la racine
 *
 * sArg (const char*): chemin saisi
 * sRootDir (const char*): dossier racine à ne pas quitter
 * sDest (char*): reçoit le chemin absolu
 * uiDestSize (size_t): taille de sDest
 *
 * sortie: (int) 0 si ok, 1 si argument absent, 2 si chemin invalide, 3 si hors du dossier racine
 */
int fResolvePath(const char* sArg, const char* sRootDir, char* sDest, size_t uiDestSize);

#endif
