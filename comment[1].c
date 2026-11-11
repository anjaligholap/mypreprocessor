#include<stdio.h>
#include"comment_removal.h"
void remove_comments(FILE *fp,FILE *fp1)
{
	int ch;
	int nxt,prev;
	while((ch=fgetc(fp))!=EOF)
	{
		if(ch=='"')
		{
			fputc(ch,fp1);
			while((ch=fgetc(fp))!=EOF)		{
				fputc(ch,fp1);
				if(ch=='\\')
				{
					ch=fgetc(fp);
					if(ch!=EOF)
						fputc(ch,fp1);
				}
				else if(ch=='"')
				{
					break;
				}
			}
		}


		else if(ch=='/')
		{
			nxt=fgetc(fp);            //STORES NEXT CHAR
			if(nxt=='/')              //if next char is /
			{
				while((ch=fgetc(fp))!='\n' && ch!=EOF);    //read until newline.....stop at newline
				if(ch=='\n')
					fputc('\n',fp1);
			}
			else if(nxt=='*')         /*    */
			{
				prev=0;
				while((ch=fgetc(fp))!=EOF)
				{
					if(ch=='\n')                 //if we get \n 
						fputc('\n',fp1);     //copy it
					if(prev=='*' && ch=='/')      // if */ is present ............break
						break;
					prev=ch;             
				}
			}
			else
			{
				fputc(ch,fp1);
				if(nxt!=EOF)
					fputc(ch,fp1);
			}
		}

		else
		{
			fputc(ch,fp1);
		}
	}

}
