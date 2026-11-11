#include<stdio.h>
#include<string.h>
#include"file_including.h"
void file_inclusion(FILE *fp,FILE *fp1)
{
	char ch[500],fname[20];
	int ch1;
	while(fgets(ch,sizeof(ch),fp)!=NULL)
	{
	int i=0,j=0;
		if(strncmp(ch,"#include",8)==0)         //TO COMPARE ONLY 8 CHARACTERS......IF FOUND include
		{
			while(ch[i]!='"' && ch[i]!='<' && ch[i]!='\0')       //go till " or <<
			i++;
			if(ch[i]=='<')                         //find <
			{
				fputs(ch,fp1);                //if found copy in fp1
				continue;
			}
			if(ch[i]=='"')                               //search for "  
			{
				i++;                             // if found incremrnt so that it goes to the actual header file names 1st alphabet
				while(ch[i]!='"'  && ch[i]!='\0')
				{
					fname[j]=ch[i];       //store header filename in fname........j=0;
					i++;
					j++;
				}
				fname[j]='\0';
				FILE *hdr=fopen(fname,"r");     //open header file in read mode
				if(hdr==NULL)
				{
					printf("cant open header file");
					continue;
				}
				while((ch1=fgetc(hdr))!=EOF)        //read header file char
				fputc(ch1,fp1);
				fclose(hdr);
                                continue;
			}
		}
		else
		{
			fputs(ch,fp1);
		}
	}
}

