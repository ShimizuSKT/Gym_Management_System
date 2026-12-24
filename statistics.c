void statistics(){
    char status[64][5], str[4096], ac[64], temp[16];
    int num = readlist(status), tot[64] = {0}, re;
    FILE *fp = fopen("statistics.txt","r");
    if(num < 0 || !fp){
        if(fp) fclose(fp);
        printf("File error.\n");
        backmenu();
        return;
    }
    // 旧版第一行的编号全挤在一起，按mem.txt核对，后面的一行一个
    int first = 1, ok = 1;
    while(fgets(str,sizeof(str),fp)){
        str[strcspn(str,"\r\n")] = 0;
        if(first && str[0]){
            FILE *mem = fopen("mem.txt","r");
            int i = 0;
            while(str[i]){
                if(!mem || fscanf(mem,"%63s%d",ac,&re) != 2 || re < 1 || re > num){
                    ok = 0;
                    break;
                }
                sprintf(temp,"%d",re);
                if(strncmp(str+i,temp,strlen(temp))){ok = 0; break;}
                tot[re]++;
                i += strlen(temp);
            }
            if(mem) fclose(mem);
        }
        else if(str[0]){
            char *p;
            long x = strtol(str,&p,10);
            if(*p || x < 1 || x > num){ok = 0; break;}
            tot[x]++;
        }
        first = 0;
        if(!ok) break;
    }
    fclose(fp);
    if(!ok){printf("statistics.txt and mem.txt do not match.\n"); backmenu(); return;}
    rep(i, 1, num){
        printf("第%d体育馆，预定总数：%d\n", i, tot[i]);
        printf("Stadium No.%d，Total Reservation Number：%d\n", i, tot[i]);
    }
    backmenu();
    return ;
}