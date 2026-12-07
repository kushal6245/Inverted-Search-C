#include "inverted_search.h"

// Find hash index using the first character
int get_index(char *word)
{
    int index;

    // Check whether the word is valid
    if(word == NULL || word[0] == '\0')
    {
        return FAILURE;
    }

    // Convert the first character into lowercase
    index = tolower((unsigned char)word[0]) - 'a';

    // Check whether the calculated index is valid
    if(index < 0 || index >= SIZE)
    {
        return FAILURE;
    }

    return index;
}