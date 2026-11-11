#include<stdio.h>
#include"comment_removal.h"
#include"macro.h"
#include"file_including.h"
#include<string.h>
int main(int argc,char *argv[])
{
	if(argc!=2)
	{
		printf("USE: ./a.out Filename.c\n");
		return 1;
	}

	FILE *fp=fopen(argv[1],"r");
	if(fp==NULL)
	{
		printf("FILE NOT THERE\n");
		return 1;
	}

	char ch[50];
	int i=0;

	while(argv[1][i]!='.' && argv[1][i])
	{
		ch[i]=argv[1][i];
		i++;
	}
	ch[i]='\0';
	strcat(ch,".i");

	FILE *fp1=fopen("t1.txt","w");	
	remove_comments(fp,fp1);
        fclose(fp);
	fclose(fp1);
        
	fp1=fopen("t1.txt","r");

        FILE *fp2=fopen("t2.txt","w");

	file_inclusion(fp1,fp2);
        fclose(fp1);
	fclose(fp2);

	fp2=fopen("t2.txt","r");
 	FILE *fp3=fopen(ch,"w");
        macro(fp2,fp3);

        fclose(fp3);
	fclose(fp2);
	return 0;
}














