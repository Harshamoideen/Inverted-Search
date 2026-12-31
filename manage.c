#include "inverted.h"

/* Adds a file to the end of the file list.
   Returns FAILURE if memory allocation fails. */
int insert_at_last(flist **head, char *data)
{

	flist *new = malloc(sizeof(flist));
	if (!new)
	{
		return FAILURE;
	}
	strcpy(new->filename ,data);
	new->link = NULL;

	/* If list is empty */
	if (*head == NULL)
	{
		*head = new;
		return SUCCESS;
	}
	flist *temp = *head;

	/* traverse to next node check next node is present or not */
	while (temp->link != NULL)
	{
		temp = temp->link;
	}

	/* establish the link between last and new node*/
	temp->link = new;

	return SUCCESS;
}

/* Prints all filenames in the file list. */
void print_list(flist *head)
{
	if (head == NULL)
	{
		printf("INFO : List is empty\n");
	}
    else
    {
	    while (head)		
	    {
		    printf("%s -> ", head -> filename);
		    head = head -> link;
	    }

	    printf("NULL\n");
    }
}

/* Removes a filename from the file list.
   Returns FAILURE if it is not found. */
int delete_element(flist **head, char *data)
{
    if(*head==NULL)
    {
        return FAILURE;
    }
    flist *temp=*head;
    flist *prev;
    while(temp != NULL)
    {
        if(strcmp(temp->filename,data)==0)
        {
            if(temp==*head)
            *head=temp->link;
            else
            prev->link=temp->link;
            free(temp);
            return SUCCESS;
        }
        prev=temp;
        temp=temp->link;
    }
return FAILURE;
}

/* Returns the hash index for a word: 0-25 for A-Z (ignoring case),
   26 for any other first character. */
int find_index(char *wordb)
{
	if(wordb[0] >= 'a' && wordb[0] <= 'z')
	{
		return wordb[0]-'a';
	}
	else if(wordb[0] >= 'A' && wordb[0] <= 'Z')
		return wordb[0]-'A';
	else
		return 26;
}

/* Checks that a file is .txt, readable, not empty and not a duplicate.
   Returns SUCCESS or FAILURE. (Only if you added validate_file.) */
int validate_files(flist **head,char *name)
{
  char *add=strrchr(name,'.');
  if(add ==NULL || strcmp(add,".txt") != 0)
  {
	fprintf(stderr,"file extention of %s is not .txt\n",name);
	return FAILURE;
  }
  FILE *fp=fopen(name,"r");
  if(fp==NULL)
  {
	fprintf(stderr,"file %s does not exist\n",name);
	return FAILURE;
  }            
  fseek(fp,0,SEEK_END);
  long size=ftell(fp);
  if(size == 0)
  {
  fprintf(stderr,"file %s is empty\n",name);
  return FAILURE;
  }
  flist *temp=*head;

  while(temp)
  {
  if(strcmp(temp->filename,name)==0)
  {
	fprintf(stderr,"%s: Duplicate file\n",name);
	return FAILURE;
  
  }
  temp=temp->link;
 }
rewind(fp);                  
fclose(fp);
return SUCCESS;
}