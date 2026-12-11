#ifndef MAIN
#define MAIN

extern char currentFile[255];

int stringLength(char* string);
int sliceInput(char* userInput, char* destCommandName, char* destArg_1, char* destArg_2, char* destArg_3);
int getAndExecuteCommand(char* userInput, char* destCommandName, char* destArg_1, char* destArg_2, char* destArg_3);
int main();

#endif