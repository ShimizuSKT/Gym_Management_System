#define rep(k, l, j) for (int k = l; k <= j; k++)
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <math.h>
#include <string.h>
#include <time.h>
#include <stdint.h>
#include <conio.h>
#include <ctype.h>
#include <errno.h>

// 一次读一行，太长就把剩下的读完
int readline1(char str[], int n){
    int i = 0, ch;
    while((ch = getchar()) != '\n' && ch != EOF){
        if(i < n - 1) str[i++] = ch;
        else i = n;
    }
    if(ch == EOF && !i) exit(0);
    if(i == n) return 0;
    str[i] = 0;
    return 1;
}
void backmenu(){
    char temp[64];
    printf("\n按回车返回菜单\nPress Enter to return.\n");
    readline1(temp,64);
}
int readnum(){
    char str[64], *p;
    do{
        if(!readline1(str, 64)) return -1;
    }while(!str[0]);
    errno = 0;
    long x = strtol(str, &p, 10);
    if(errno || p == str || *p || x < 0 || x > INT_MAX) return -1;
    return (int)x;
}
int readpw(char pw[]){
    int i = 0, ct;
    while((ct = getch()) != '\r'){
        if(ct == 0 || ct == 224){getch(); continue;}
        if(ct == '\b'){
            if(i){i--; printf("\b \b");}
            continue;
        }
        if(i < 63) pw[i] = ct;
        i++;
        printf("*");
    }
    if(i > 63) return 0;
    pw[i] = 0;
    return i && !strpbrk(pw, " \t\n\r\v\f");
}
#include "welcome.c"
#include "end.c"
#include "functionprint.c"
#include "accountcheck.c"
#include "logwrite.c"
#include "statuscheck.c"
#include "announcement.c"
#include "statuschange.c"
#include "logread.c"
#include "increase.c"
#include "announcementmanage.c"
#include "statistics.c"
#include "stadiumadd.c"
#include "debug.c"
