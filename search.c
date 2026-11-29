#include "inverted_search.h"

int search(main_node *HT[])
{
    char word[50];
    int index;

    printf("Enter the word to search: ");

    if (scanf("%49s", word) != 1)
    {
        return FAILURE;
    }

    index = hash_function(word);
    printf("Index: %d\n", index);

    main_node *m_temp = HT[index];
    if (m_temp == NULL)
{
    printf("Bucket %d is empty\n", index);
}

    while (m_temp != NULL)
    {
        if (strncmp(m_temp->word, word, 50) == 0)
        {
            printf("Word: %s\n", m_temp->word);
            printf("File count: %d\n", m_temp->file_count);

            sub_node *s_temp = m_temp->sub_link;

            while (s_temp != NULL)
            {
                printf("File name: %s\n", s_temp->file_name);
                printf("Word count: %d\n", s_temp->word_count);

                s_temp = s_temp->sub_link;
            }

            return SUCCESS;
        }

        m_temp = m_temp->main_link;
    }

    printf("DATA_NOT_FOUND\n");

    return FAILURE;
}