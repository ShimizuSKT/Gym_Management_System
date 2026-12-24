int increase(char *new_username, char *new_password)
{
    // admin.txt里写过的账号不能自己注册
    if(accountcheck(new_username,new_password) != -1 || admincheck(new_username)){
        printf("该用户名已被占用。\nUsername unavailable.\n");
        return 0;
    }
    FILE *fp = fopen("date.txt","a");
    if(fp == NULL) return 0;
    int temp11 = fprintf(fp,"\n%s\t%s",new_username,new_password);
    if(fclose(fp) || temp11 < 0) return 0;
    printf("注册成功！\nRegister success.\n");
    return 1;
}
