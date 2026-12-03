#include "get_next_line.h"

int main()
{    
    char    *str;
    int     i;
    char    *str2;
    char    *str3;
    char    *str4;
    
    i = open("neji.txt",  O_RDONLY);
    str2 = malloc(BUFFER_SIZE);
    str = malloc(BUFFER_SIZE);
    str = get_next_line(i);
    printf("%s\n", str);
    str2 = get_next_line(i);
    printf("%s\n", str2);
    str3 = get_next_line(i);
    printf("%s\n", str3);
    str4 = get_next_line(i);
    printf("%s\n", str4);
    close(i);
}
