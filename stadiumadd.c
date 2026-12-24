void stadiumadd(){
    printf("输入1还原现有所有场馆，输入2以新建场馆：\n");
    printf("Enter 1 to reset all stadium status, enter 2 to add a new stadium.\n");
    int temp223 = readnum();
    char status[64][5];
    int num = readlist(status);
    if(num < 0) printf("list.txt error\n");
    else if(temp223 == 1 || (temp223 == 2 && num < 63)){
        if(temp223 == 2) num++;
        rep(i,1,num){
            if(temp223 == 1 || i == num){
                rep(j,1,3) status[i][j] = '0';
            }
        }
        if(writelist(num,status)) printf("修改成功\nDone.\n");
        else printf("Write failed.\n");
    }
    else printf("Invalid operation or stadium limit reached.\n");
    backmenu();
}
