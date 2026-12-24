void logread()
{
	system("cls");
	FILE *fp = fopen("log.txt", "r");
	if(fp == NULL){printf("cannot open file\n"); backmenu(); return;}
    int ch;
	while ((ch = fgetc(fp)) != EOF)
		printf("%c", ch);
	fclose(fp);
	backmenu();
	return;
}