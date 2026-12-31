#include "inverted.h"

/* Reads every file in the list and records each word's
   count per file in the hash table. */
int create_database(flist **head,mainnode_t **hash)
{
	flist *temp=*head;
	int index;
	while(temp)
	{
		FILE *ft=fopen(temp->filename,"r");
		if(!ft)
			return FAILURE;
		char wordb[25];
		while(fscanf(ft,"%24s",wordb)==1)
		{

			index=find_index(wordb);

			if(hash[index]==NULL)
			{
				mainnode_t *mnew=malloc(sizeof(mainnode_t));
				if(!mnew)
					return FAILURE;

				hash[index]=mnew;
				subnode_t *snew=malloc(sizeof(subnode_t));
				if(!snew)
					return FAILURE;

				mnew->link=NULL;
				strcpy(mnew->word,wordb);
				mnew->sublink=snew;
				mnew->file_count=1;

				strcpy(snew->filename,temp->filename); 
				snew->link=NULL;
				snew->word_count=1;
			}
			else
			{
				mainnode_t *mtemp= hash[index];
				mainnode_t *mptemp=NULL;
				while(mtemp)
				{
					if(strcmp(mtemp->word,wordb)==0)
					{
						subnode_t *stemp=mtemp->sublink;
						subnode_t *sptemp=NULL;
						while(stemp)
						{
							if(strcmp(stemp->filename,temp->filename)==0)
							{
								stemp->word_count++;
								break;
							}
							sptemp=stemp;
							stemp=stemp->link;
						}
						if(stemp==NULL)
						{
							subnode_t *snew=malloc(sizeof(subnode_t));
							if(!snew)
								return FAILURE;

							strcpy(snew->filename,temp->filename);
							snew->link=NULL;
							snew->word_count=1;

							sptemp->link=snew;
							mtemp->file_count++;
						}
						break;
					}
					mptemp=mtemp;
					mtemp=mtemp->link;
				}
				if(mtemp==NULL)
				{
					mainnode_t *mnew=malloc(sizeof(mainnode_t));
					if(!mnew)
						return FAILURE;

					mnew->link=NULL;
					strcpy(mnew->word,wordb);
					mnew->file_count=1;
					mptemp->link=mnew;

					subnode_t *snew=malloc(sizeof(subnode_t));
					mnew->sublink=snew;
					strcpy(snew->filename,temp->filename);
					snew->word_count=1;
					snew->link=NULL;
				}
			}
		}
		fclose(ft);
		temp=temp->link;
	}
	return SUCCESS;
}

/* Prints each used bucket with its words, file counts and word counts. */
int display(mainnode_t **hash)
{
    int flag=0;
    printf("\n%-8s %-20s %-8s %-25s %-8s\n", "Index", "Word", "Files", "Filename", "Count");
    printf("-----------------------------------------------------------------------------\n\n");
	for(int i=0; i<SIZE; i++)
	{
		if(hash[i] != NULL)
		{
            flag=1;
			mainnode_t *mtemp=hash[i];
			while(mtemp)
			{
				subnode_t *stemp=mtemp->sublink;
                int first=1;
				while(stemp)
				{
                    if(first)
                    {
					printf("%-8d %-20s %-8d %-25s %-8d\n",i,mtemp->word,mtemp->file_count,stemp->filename,stemp->word_count);
                    first=0;
                    }
                    else
                    {
                        printf("%-8s %-20s %-8s %-25s %-8d\n"," "," "," ",stemp->filename,stemp->word_count);
                    }
					stemp=stemp->link;
				}
				mtemp=mtemp->link;
			}
			printf("\n");
		}
	}
    if(flag)
    return SUCCESS;

    return FAILURE;
}

/* Asks for a word and shows the files containing it and how often. */
int search_database(mainnode_t **hash)
{
	char word[25];
	printf("Enter the word you want to search: ");
	if(scanf("%24s",word) !=1)
    return FAILURE;

	int index=find_index(word);
	mainnode_t *mtemp=hash[index];
	while(mtemp)
	{
		if(strcmp(mtemp->word,word)==0)
		{
			printf("word %s is present in %d files\n",word,mtemp->file_count);
			subnode_t *stemp=mtemp->sublink;
			while(stemp)
			{
				printf("\tIn %s %d times\n",stemp->filename,stemp->word_count);
				stemp=stemp->link;
			}
		}
		mtemp=mtemp->link;
	}

    printf("word %s not found\n",word);
	return SUCCESS;
}

/* Writes the hash table to a .txt file in '#index;...;#' format. */
int save_database(mainnode_t **hash)
{
	char filename[50];
	printf("Enter a filename to save the database: ");
	scanf("%s",filename);

	char *add=strrchr(filename,'.');
	if(add == NULL || strcmp(add,".txt") != 0)
	{
		fprintf(stderr,"file extention must be .txt\n");
		return FAILURE;
	}
	FILE *fs=fopen(filename,"w");
	if(fs==NULL)
		return FAILURE;

	for(int i=0; i<SIZE; i++)
	{
		if(hash[i] != NULL)
		{
			fprintf(fs,"#%d;",i);
			mainnode_t *mtemp=hash[i];
			while(mtemp)
			{
				fprintf(fs,"%s;%d;",mtemp->word,mtemp->file_count);
				subnode_t *stemp=mtemp->sublink;
				while(stemp)
				{
					fprintf(fs,"%s;%d;",stemp->filename,stemp->word_count);
					stemp=stemp->link;
				}
				mtemp=mtemp->link;
			}
			fprintf(fs,"#\n");
		}
	}
	fclose(fs);
	return SUCCESS;
}

/* Loads a saved database into the hash table and removes
   already indexed files from the file list. */
int update_database(mainnode_t **hash,flist **head)
{
    flist *res_head = NULL;
	char filename[50];
	printf("Enter the file you want to update in the database: ");
	scanf("%s",filename);

	char *add=strrchr(filename,'.');
	if(add == NULL || strcmp(add,".txt") != 0)
	{
		fprintf(stderr,"file extention must be .txt\n");
		return FAILURE;
	}
	FILE *fs=fopen(filename,"r");
	if(fs==NULL)
    {
        fclose(fs);
		return FAILURE;
    }
	fseek(fs,0,SEEK_SET);
	if(fgetc(fs)!='#')
	{
        fclose(fs);
		return FAILURE;
	}
    rewind(fs);
	fseek(fs,-2,SEEK_END);
	if(fgetc(fs) != '#')
	{
        fclose(fs);
		return FAILURE;
	}
    rewind(fs);
	char line[1000];
    //fgets(line,sizeof(line),fs)
	while(fscanf(fs," %999[^\n]",line)==1)
	{
		char *token=strtok(line,"#;");
		int index=atoi(token);
		token=strtok(NULL,"#;");
		while(token != NULL)
		{
			mainnode_t *mnew=malloc(sizeof(mainnode_t));
			if(!mnew)
				return FAILURE;

            mnew->link=NULL;
            mnew->sublink=NULL;
			if(hash[index]==NULL)
			{
				hash[index]=mnew;
			}
			else
			{
				mainnode_t *mtemp=hash[index];
				while(mtemp->link)
				{
					mtemp=mtemp->link;
				}
				mtemp->link=mnew;
			}
			strcpy(mnew->word,token);
			token=strtok(NULL,"#;");
			int count=atoi(token);
			mnew->file_count=count;
			for(int i=0;i<count;i++)
			{
				subnode_t *snew=malloc(sizeof(subnode_t));
				if(!snew)
					return FAILURE;
                snew->link=NULL;
				if(mnew->sublink==NULL)
				{
					mnew->sublink=snew;
				}
				else
				{
					subnode_t *stemp = mnew->sublink;
					while(stemp->link)
					{
						stemp=stemp->link;
					}
					stemp->link=snew;
				}
				token=strtok(NULL,"#;");
				strcpy(snew->filename,token);
                int flag=0;
                flist *temp=res_head;
                    while(temp)
                    {
                        if(strcmp(temp->filename,token)==0)
                        {
                            flag=1;
                            break;
                        } 
                        temp=temp->link;
                    }
                    if(flag==0)
                    insert_at_last(&res_head,token);

				token=strtok(NULL,"#;");
				snew->word_count=atoi(token);	     
			}
            token = strtok(NULL, "#;");
		}
	}
    //print_list(res_head);
    //update list by removing common
    flist *tempr=res_head;
    while(tempr)
    {
        flist *templ = *head; 
        while(templ)
        {
            if(strcmp(templ->filename,tempr->filename)==0)
            {
                delete_element(head,templ->filename);
                break;
            }
            templ=templ->link;
        }
        tempr=tempr->link;
    }
    print_list(*head);

    fclose(fs);
	return SUCCESS;
}
