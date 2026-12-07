#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>
# include <stdio.h>
# include <stddef.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE  1844674407
# endif

char    *get_next_line(int fd);
char    *ft_strjoin(char *s1, char *s2, int lenn);
size_t  ft_len(char *str);


#endif
