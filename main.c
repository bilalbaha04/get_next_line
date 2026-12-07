#include "get_next_line.h"

int main()
{    
    char    *str;
    int     i;
    
    i = open("neji.txt",  O_RDONLY);
    // str = get_next_line(i);
    // printf("%s", str);
    // str = get_next_line(i);
    // printf("%s", str);
    // str = get_next_line(i);
    // printf("%s", str);
    // str = get_next_line(i);
    // printf("%s\n", str);




    while ((str = get_next_line(i)) != NULL)
    {
        printf("%s", str);
        free(str);
    }



    close(i);
} 
