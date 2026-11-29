#include "inverted_search.h"

// Insert a new sub node at the beginning
int insert_at_first(main_node **main, sub_node **sub, char *file_name)
{
    sub_node *new_sub = malloc(sizeof(sub_node));

    if (new_sub == NULL)
    {
        return FAILURE;
    }

    strcpy(new_sub->file_name, file_name);
    new_sub->word_count = 1;
    new_sub->sub_link = *sub;

    *sub = new_sub;

    (*main)->file_count++;

    return SUCCESS;
}