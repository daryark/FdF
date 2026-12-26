/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dyarkovs <dyarkovs@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/09 14:54:35 by dyarkovs          #+#    #+#             */
/*   Updated: 2024/02/19 20:24:51 by dyarkovs         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# include <errno.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <fcntl.h>

typedef struct s_gnl_lst
{
	char				*cont;
	struct s_gnl_lst	*next;
}	t_gnl_lst;

char	*get_next_line(int fd);
void	gnl_clear(int fd);

void	*ft_calloc_gnl(size_t count, size_t size);
void	clean_node(t_gnl_lst **lst);
int		find_newline(t_gnl_lst	*lst);
size_t	lst_cont_len(t_gnl_lst *lst);

#endif
