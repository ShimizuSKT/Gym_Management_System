int accountcheck(char *username, char *password)
{
    FILE *fp = fopen("date.txt","r");
    char ac[64], pw[64], str[256], temp;
    if(fp == NULL){
        printf("cannot open date.txt\n");
        exit(1);
    }
    while(fgets(str, sizeof(str), fp)){
        // 每行一对账号密码
        if(sscanf(str,"%63s%63s %c", ac, pw, &temp) != 2) continue;
        if(strcmp(ac, username) == 0){
            fclose(fp);
            return strcmp(pw, password) == 0;
        }
    }
    fclose(fp);
    return -1;
}

int admincheck(char ac[]){
    FILE *fp = fopen("admin.txt","r");
    char str[256];
    if(fp == NULL) return 0;
    while(fgets(str, sizeof(str), fp)){
        str[strcspn(str,"\r\n")] = 0;
        if(strcmp(ac,str) == 0){
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}
