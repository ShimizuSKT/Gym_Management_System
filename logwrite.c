void logwrite(char username[]){
    FILE *fp = fopen("log.txt","a");
    if(fp == NULL){printf("cannot open log.txt\n"); return;}
    fprintf(fp,"login_username:%s\n", username);
    fclose(fp);
}
