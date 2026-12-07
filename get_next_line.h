/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bbaha <bbaha@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:20:14 by bbaha             #+#    #+#             */
/*   Updated: 2026/12/07 17:53:31 by bbaha            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>
# include <stdio.h>
# include <stddef.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE  104568
# endif

char    *get_next_line(int fd);
char    *ft_strjoin(char *s1, char *s2, int lenn);
char	*cpy(char *save, char *str, size_t a);
size_t	check_nl(char *save, size_t *i);
size_t  ft_len(char *str);


#endif
