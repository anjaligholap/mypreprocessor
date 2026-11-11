#include<stdio.h>                                                                                      
#include<string.h>
#include"macro.h"
#include<ctype.h>
#define MAX_MACROS 100
#define MAX_NAME_LEN 100
#define MAX_VAL_LEN 400
#define MAX_LINE_LEN 500

void macro(FILE *fp,FILE *fp1 )
{
	char line[MAX_LINE_LEN];
	char name[MAX_MACROS][MAX_NAME_LEN];
	char value[MAX_MACROS][MAX_VAL_LEN];
	int c=0,i,j,k;
	while(fgets(line,sizeof(line),fp)!=NULL)
	{
		char *ptr=line;	
		while(*ptr==' '|| *ptr=='\t')
			ptr++;
		if(strncmp(ptr,"#define",7)==0)
		{
			ptr+=7;
			while(*ptr==' '|| *ptr=='\t')
				ptr++;
			j=0;	

			while(*ptr!='\0' && *ptr!=' ' && *ptr!='\t' && *ptr!='\n' && *ptr!='\r')
			{
				if(j<MAX_NAME_LEN-1)
				{
					name[c][j++]=*ptr;
				}
				ptr++;
			}
			name[c][j]='\0';
			while(*ptr==' ' || *ptr=='\t')
				ptr++;
			j=0;
			while(*ptr!='\0' && *ptr!='\n'  && *ptr!='\r')
			{
				if(j<MAX_VAL_LEN-1)
				{
					value[c][j++]=*ptr;
				}
				ptr++;
			}
			value[c][j]='\0';
			if(c<MAX_MACROS-1)
			{
				c++;


			}		
		}
	}
	rewind(fp);
	while(fgets(line,sizeof(line),fp)!=NULL)
	{
		char *ptr=line;
		while(*ptr==' ' || *ptr=='\t')
			ptr++;
		if(strncmp(line,"#define",7)==0){
			continue;
		}
		i=0;
		while( line[i]!='\0')
		{
			if(isalpha(line[i]) || (line[i]=='_'))
			{
				char word[MAX_NAME_LEN];
				int w=0;
				while(isalnum(line[i]) || line[i]=='_')
				{
					if(w<MAX_NAME_LEN-1)
						word[w++]=line[i];
					i++;
				}

				word[w]='\0';
				int found_index=-1;
				for(k=0;k<c;k++)
				{


					if(strcmp(word,name[k])==0)
					{
						found_index=k;
						break;
					}
				}
				if(found_index!=-1)
				{
					fputs(value[found_index],fp1);
				}
				else
				{
					fputs(word,fp1);
				}
			}
			else
			{
				fputc(line[i],fp1);
				i++;
			}
		}
	}
}



