#include "accounts.h"
#include "console.h"
#include "menu.h"
#include <stdio.h>
#include <string.h>

static bool valid_field(const char *text) { return *text && !strpbrk(text, " \t\r\n\v\f"); }

static bool login(char *name, bool admin_only) {
    for (int attempt = 0; attempt < 5; ++attempt) {
        char password[NAME_SIZE];
        printf("账号 (Account): ");
        bool valid = read_line(name, NAME_SIZE) && valid_field(name);
        printf("密码 (Password): ");
        bool entered = read_password(password, sizeof password);
        putchar('\n');
        if (!valid || !entered || !valid_field(password)) {
            puts("账号或密码格式错误 / Invalid input.");
            continue;
        }
        AuthResult result = authenticate(name, password);
        if (result == ACCOUNT_ERROR) {
            puts("无法读取账号文件 / Cannot read date.txt");
            return false;
        }
        if (result == AUTHENTICATED) {
            if (admin_only && !is_admin(name))
                return false;
            if (!log_login(name))
                puts("无法写入日志 / Cannot write log.txt");
            return true;
        }
        if (result == UNKNOWN_USER && !admin_only) {
            char answer[8];
            puts("账号不存在，是否注册？ / Sign up? (Y/N)");
            if (!read_line(answer, sizeof answer) || strcmp(answer, "Y"))
                continue;
            if (!register_user(name, password)) {
                puts("注册失败 / Registration failed.");
                continue;
            }
            puts("注册成功 / Register success.");
            if (!log_login(name))
                puts("无法写入日志 / Cannot write log.txt");
            return true;
        }
        puts("账号或密码错误 / Invalid password.");
    }
    puts("已达到五次尝试上限 / Too many attempts.");
    return false;
}

int main(void) {
    init_console();
    puts("明德至善 好学力行\n欢迎使用中国矿业大学（北京）体育场馆预约系统");
    char name[NAME_SIZE];
    if (!login(name, false))
        return 1;
    for (;;) {
        int choice = menu();
        if (choice == 7)
            return 0;
        clear_screen();
        if (choice == 1145141919) {
            char admin[NAME_SIZE];
            if (is_admin(name) && login(admin, true)) {
                int action = menu();
                if (action == 7)
                    continue;
                dispatch(action, admin);
            } else {
                puts("仅限管理员使用 / Admin only.");
            }
        } else {
            dispatch(choice, name);
        }
        wait_for_enter();
    }
}
