void debug()
{
    int fs;
    char pw[64], ac[64];
    int lc = 0;
    while (1) //身份查验，偷懒没做成模块，主要是做成模块不好直接结束程序
    {
        lc++;
        printf("请输入您的帐号\n");
        printf("Please enter your account to login\n");
        printf("账号(Account):");
        int ok = readline1(ac,64) && ac[0] && !strpbrk(ac," \t\r\n\v\f");
        printf("\n请输入您的密码\n");
        printf("Please enter your pw\n");
        printf("密码(pw):");
        int result = readpw(pw) && ok ? accountcheck(ac, pw) : 0;
        printf("\n");
        if (result == 1)
        {
            break;
        }
        else if (result == 0)
        {
            printf("密码错误，请重试\n");
        }
        else if (result == -1)
        {
            printf("用户不存在\n");
        }
        if (lc == 5)
        {
            printf("您的尝试错误次数已超过五次,系统即将关闭\n");
            printf("You have failed for five times, system closing.\n");
            Sleep(3000);
            system("cls");
            return ;
        }
        printf("\n");
    }
    system("cls");
    functionprint();
    if(!admincheck(ac)) return;
    fs = readnum();
    switch(fs){
        case 0: announcement(); break;
        case 1: statuscheck(); break;
        case 2: statuschange(ac); break;
        case 3: stadiumadd(); break;
        case 4: statistics(); break;
        case 5: logread(); break;
        case 6: announcementmanage(); break;
        default: printf("Function not exist.\n"); backmenu();
    }
}
