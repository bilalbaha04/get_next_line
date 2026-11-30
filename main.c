#include "get_next_line.h"

int main()
{    
    char    *str;
    int     i;
    
    i = open("neji.txt",  O_RDONLY);
    str = malloc(BUFFER_SIZE);
    str = get_next_line(i);
    printf("%s", str);
}