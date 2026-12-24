void statuschange(char username[]){
    printf("请输入您想要预定的场馆编号：\n");
    printf("Please enter the number of the stadium you want to reservate:\n");
    int re = readnum(), date;
    printf("请输入您想要预定的日期（1代表今天，2代表明天，3代表后天）：\n");
    printf("Please enter the date of your reservation(1 is today, 2 for tomorrow, 3 for the day after tomorrow):\n");
    date = readnum();
    char status[64][5];
    int number = readlist(status);
    if(number < 0) printf("list.txt error\n");
    else if(re < 1 || re > number || date < 1 || date > 3)
        printf("场馆或日期不存在\nInvalid stadium or date.\n");
    else if(status[re][date] == '0'){
        FILE *fp = fopen("mem.txt","a");
        FILE *fp2 = fopen("statistics.txt","a");
        status[re][date] = '1';
        if(!fp || !fp2 || !writelist(number,status)){
            if(fp) fclose(fp);
            if(fp2) fclose(fp2);
            printf("Write failed.\n");
            backmenu();
            return;
        }
        int a = fprintf(fp,"%s %d\n",username,re);
        int b = fprintf(fp2,"\n%d",re);
        int x = fclose(fp), y = fclose(fp2);
        if(a < 0 || b < 0 || x || y) printf("场馆已锁定，记录写入失败\n");
        else printf("场馆可用，预定成功\nStadium available, reservation done.\n");
        backmenu();
        return;
    }
    else printf("场馆不可用，预定失败\nStadium unavailable, reservation cancel.\n");
    backmenu();
}
