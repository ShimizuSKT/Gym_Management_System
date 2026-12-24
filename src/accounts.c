#include "accounts.h"
#include <stdio.h>
#include <string.h>

AuthResult authenticate(const char *name, const char *password) {
    FILE *file = fopen("date.txt", "r");
    if (!file)
        return ACCOUNT_ERROR;
    AuthResult result = UNKNOWN_USER;
    char line[256], account[NAME_SIZE], secret[NAME_SIZE], extra;
    while (fgets(line, sizeof line, file)) {
        if (sscanf(line, "%63s %63s %c", account, secret, &extra) != 2)
            continue;
        if (strcmp(account, name) == 0) {
            result = strcmp(secret, password) == 0 ? AUTHENTICATED : WRONG_PASSWORD;
            break;
        }
    }
    if (ferror(file))
        result = ACCOUNT_ERROR;
    fclose(file);
    return result;
}

bool is_admin(const char *name) {
    FILE *file = fopen("admin.txt", "r");
    if (!file)
        return false;
    char line[256];
    bool found = false;
    while (fgets(line, sizeof line, file)) {
        line[strcspn(line, "\r\n")] = '\0';
        if (strcmp(line, name) == 0) {
            found = true;
            break;
        }
    }
    fclose(file);
    return found;
}

bool register_user(const char *name, const char *password) {
    if (is_admin(name) || authenticate(name, password) != UNKNOWN_USER)
        return false;
    FILE *file = fopen("date.txt", "a");
    if (!file)
        return false;
    int written = fprintf(file, "\n%s\t%s", name, password);
    return fclose(file) == 0 && written > 0;
}

bool log_login(const char *name) {
    FILE *file = fopen("log.txt", "a");
    if (!file)
        return false;
    int written = fprintf(file, "login_username:%s\n", name);
    return fclose(file) == 0 && written > 0;
}
