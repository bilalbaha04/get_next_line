/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bbaha <bbaha@student.1337.ma>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 00:20:14 by bbaha             #+#    #+#             */
/*   Updated: 2026/12/09 07:06:46 by bbaha            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <unistd.h>
# include <stdlib.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

char	*get_next_line(int fd);
char	*check_save(char *str, char **save);
char	*next_l(char *str, char *next, char **save, size_t size);
ssize_t	reader(char **str, char **save, int fd);
char	*ft_strjoin(char *s1, char *s2, size_t lenn);
char	*cpy(char *str, size_t a);
size_t	check_nl(char *save, size_t *i);
size_t	check_newl(char *str);
size_t	ft_len(char *str);

#endif
