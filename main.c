
/*
 * Project     : Inverted Search
 * Description : Indexes the words in .txt files and shows which files
 *               contain a word, and how many times. Uses a hash table
 *               of 27 buckets with linked lists of words and files.
 * Advantage   : Once the database is created, searching is easier and
 *               faster, as the files are not read again for each word.
 * Features    : Create, display, search, save and update database
 * Usage       : ./a.out file1.txt file2.txt
 */
#include "inverted.h"

int main(int argc,char *argv[])
{
	if(argc<2)
    {
        fprintf(stderr,"Usage: %s <file1> <file2>\n",argv[0]);
		return FAILURE;
    }

	flist *fhead=NULL;
	mainnode_t *hash[SIZE];

	for(int i=0;i<SIZE;i++)
	{
		hash[i] = NULL;
	}


	for(int i=1;i<argc;i++)
	{
		if(validate_files(&fhead,argv[i])==SUCCESS)
			insert_at_last(&fhead,argv[i]);
	}

	print_list(fhead);

	int n;
	int created=0;
	int updated=0;
    int empty=0;
	do
	{
        printf("\n-----------------------------\n");
        printf("  Inverted Search Main Menu\n");
        printf("-----------------------------\n");

		printf("1. Create Database\n2. Display Database \n3. Search Database\n4. Update Database\n5. Save Database\n6. Exit\nEnter your choice : ");
		if (scanf("%d", &n) != 1)
		{
			fprintf(stderr, "Invalid input, exiting\n");
			break;
		}

		switch(n)
		{
			case 1:
				if(created)
					fprintf(stderr,"Database is already created\n");
                else if(fhead==NULL)
                {
                    fprintf(stderr,"No new files to add to the database\n");
                }
				else if(create_database(&fhead ,hash)==FAILURE)
					fprintf(stderr,"error\n");
				else 
				{
					created=1;
					printf("Database created successfully\n");
				}
				break;

			case 2:
				if(display(hash)==FAILURE)
                {
                    empty=1;
                    printf("Database is Empty\n");
                }
				break;

			case 3:
                if(empty || created==0)
                { 
                    fprintf(stderr,"Search failed: database is empty\n");
                }
				else if(search_database(hash)==FAILURE)
				{
					fprintf(stderr,"Search failed: could not read the word\n");
				}
				break;

			case 4:
				if(created)
					fprintf(stderr,"Update is not possible after create\n");
				else if(updated)
					fprintf(stderr,"Database is already updated\n");
				else if(update_database(hash,&fhead) == FAILURE)
					fprintf(stderr,"Error\n");
				else
				{
					updated=1;
					printf("Database updated successfully\n");
				}
				break;

			case 5:
                if(empty || created==0)
                { 
                    fprintf(stderr,"Database is Empty\n");
                }
				else if(save_database(hash)==FAILURE)
				{
					fprintf(stderr,"Error\n");
				}
				break;

            case 6:
            return SUCCESS;

			default :
				printf("invalid\n");

		}

	}while(n!=6);

return SUCCESS;
}
