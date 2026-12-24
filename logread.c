void logread()
{
	system("cls");
	FILE *fp = fopen("log.txt", "r");
	if(fp == NULL){printf("cannot open file\n"); getchar(); return;}
    int ch;
	while ((ch = fgetc(fp)) != EOF)
		printf("%c", ch);
	fclose(fp);
	getchar();
	return;
}