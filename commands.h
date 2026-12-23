#ifndef COMMANDS
#define COMMANDS

#define CAT_DEFAULT_LIMIT 512
#define CAT_MAX_LIMIT 8192

int cd_command (const char* arg_1, const char* rootDir);
int mkdir_command (const char* arg_1, const char* rootDir);
int touch_command (const char* arg_1, const char* rootDir);
int cp_command (const char* arg_1, const char* arg_2, const char* rootDir);
int mv_command (const char* arg_1, const char* arg_2, const char* rootDir);
int rm_command (const char* arg_1, const char* arg_2, const char* rootDir);
int rmdir_command (const char* arg_1, const char* arg_2, const char* rootDir);
int cat_command (const char* arg_1, const char* arg_2, const char* rootDir);

#endif
