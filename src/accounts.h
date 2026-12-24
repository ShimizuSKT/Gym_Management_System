#pragma once
#include <stdbool.h>
enum { NAME_SIZE = 64 };
typedef enum { ACCOUNT_ERROR, UNKNOWN_USER, WRONG_PASSWORD, AUTHENTICATED } AuthResult;

AuthResult authenticate(const char *name, const char *password);
bool is_admin(const char *name);
bool register_user(const char *name, const char *password);
bool log_login(const char *name);
