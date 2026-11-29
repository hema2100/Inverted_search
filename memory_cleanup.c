#include "inverted_search.h"

void free_database(main_node *HT[])
{
    int i;

    for (i = 0; i < HT_SIZE; i++)
    {
        main_node *m_temp = HT[i];

        while (m_temp != NULL)
        {
            sub_node *s_temp = m_temp->sub_link;

            while (s_temp != NULL)
            {
                sub_node *s_del = s_temp;
                s_temp = s_temp->sub_link;
                free(s_del);
            }

            main_node *m_del = m_temp;
            m_temp = m_temp->main_link;
            free(m_del);
        }

        HT[i] = NULL;
    }
}

void free_file_list(file_list **head)
{
    file_list *temp;

    while (*head != NULL)
    {
        temp = *head;
        *head = (*head)->link;
        free(temp);
    }
}