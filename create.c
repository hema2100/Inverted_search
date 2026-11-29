#include "inverted_search.h"

// Find the hash index using the first character
int hash_function(char *word)
{
    if (isalpha((unsigned char)word[0]))
    {
        return tolower((unsigned char)word[0]) - 'a';
    }
    else
    {
        return 26;
    }
}

// Create database from the input files
int create_database(file_list *head, main_node *HT[])
{
    FILE *fp;
    char word[50];
    int index;

    file_list *f_temp = head;

    while (f_temp != NULL)
    {
        fp = fopen(f_temp->file_name, "r");

        if (fp == NULL)
        {
            printf("File open failure\n");
            return FAILURE;
        }

        while (fscanf(fp, "%49s", word) == 1)
        {
            index = hash_function(word);

            main_node *m_temp = HT[index];
            main_node *prev = NULL;

            // Search for the word in the hash table
            while (m_temp != NULL)
            {
                if (strcmp(m_temp->word, word) == 0)
                {
                    break;
                }

                prev = m_temp;
                m_temp = m_temp->main_link;
            }

            // Create a new main node if word is not found
            if (m_temp == NULL)
            {
                main_node *new_main = malloc(sizeof(main_node));

                if (new_main == NULL)
                {
                    fclose(fp);
                    return FAILURE;
                }

                strcpy(new_main->word, word);
                new_main->file_count = 0;
                new_main->sub_link = NULL;
                new_main->main_link = NULL;

                if (HT[index] == NULL)
                {
                    HT[index] = new_main;
                }
                else
                {
                    prev->main_link = new_main;
                }

                m_temp = new_main;
            }

            // Search for the filename in the sub node list
            sub_node *s_temp = m_temp->sub_link;

            while (s_temp != NULL)
            {
                if (strcmp(s_temp->file_name, f_temp->file_name) == 0)
                {
                    break;
                }

                s_temp = s_temp->sub_link;
            }

            // Increment word count if filename already exists
            if (s_temp != NULL)
            {
                s_temp->word_count++;
            }
            else
            {
                // Insert a new filename sub node
                if (insert_at_first(&m_temp, &m_temp->sub_link,
                                    f_temp->file_name) == FAILURE)
                {
                    fclose(fp);
                    return FAILURE;
                }
            }
        }

        fclose(fp);
        f_temp = f_temp->link;
    }

    printf("Database created successfully\n");

    return SUCCESS;
}