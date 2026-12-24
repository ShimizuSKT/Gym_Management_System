// 老的list.txt有的换行有的不换行
int readlist(char status[][5]){
    FILE *fp = fopen("list.txt","r");
    int number;
    char tt;
    if(!fp) return -1;
    if(fscanf(fp,"%d",&number) != 1 || number < 0 || number > 63){
        fclose(fp);
        return -1;
    }
    rep(i,1,number){
        rep(j,1,3){
            if(fscanf(fp," %c",&tt) != 1 || (tt != '0' && tt != '1')){
                fclose(fp);
                return -1;
            }
            status[i][j] = tt;
        }
    }
    int extra = fscanf(fp," %c",&tt);
    fclose(fp);
    return extra == 1 ? -1 : number;
}
int writelist(int number, char status[][5]){
    FILE *fp = fopen("temp.txt","w");
    if(!fp) return 0;
    fprintf(fp,"%d\n",number);
    rep(i,1,number){
        rep(j,1,3) fputc(status[i][j],fp);
        fprintf(fp,"\n");
    }
    int err = ferror(fp);
    if(fclose(fp) || err) return 0;
    return MoveFileExA("temp.txt","list.txt",MOVEFILE_REPLACE_EXISTING);
}
void statuscheck(){
    char status[64][5];
    int number = readlist(status);
    if(number < 0) printf("list.txt error\n");
    rep(i, 1, number){
        printf("场馆%d三天状态(Stadium%d)：", i, i);
        rep(l, 1, 3){
            if(status[i][l] == '0') printf("可用(Available)     ");
            else printf("不可用(Unavailable) ");
        }
        printf("\n");
    }
    backmenu();

    return ;
}
