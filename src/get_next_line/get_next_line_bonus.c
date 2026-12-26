/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dyarkovs <dyarkovs@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/09 14:56:14 by dyarkovs          #+#    #+#             */
/*   Updated: 2024/02/19 20:24:43 by dyarkovs         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

#define GNL_FD_LIMIT 1024

static t_gnl_lst	*g_lines[GNL_FD_LIMIT];

void	gnl_clear(int fd)
{
	int	error;

	if (fd < 0 || fd >= GNL_FD_LIMIT)
		return ;
	error = errno;
	while (g_lines[fd])
		clean_node(&g_lines[fd]);
	errno = error;
}

static void	prep_nextline(t_gnl_lst **lst)
{
	char	*rest;

	while (*lst)
	{
		rest = strchr((*lst)->cont, '\n');
		if (rest && rest[1])
		{
			rest++;
			memmove((*lst)->cont, rest, strlen(rest) + 1);
			return ;
		}
		clean_node(lst);
	}
}

static char	*do_line(t_gnl_lst *lst)
{
	char	*buf;
	size_t	len;
	size_t	b;
	size_t	l;

	len = lst_cont_len(lst);
	buf = ft_calloc_gnl(sizeof(char), len + 1);
	if (!buf)
		return (NULL);
	b = 0;
	l = 0;
	while (b < len)
	{
		if (!lst->cont[l])
		{
			lst = lst->next;
			l = 0;
		}
		buf[b++] = lst->cont[l++];
	}
	return (buf);
}

static int	ft_lstadd(t_gnl_lst **lst, char *buf)
{
	t_gnl_lst	*node;

	node = malloc(sizeof(t_gnl_lst));
	if (!node)
		return (0);
	while (*lst)
		lst = &(*lst)->next;
	*lst = node;
	node->cont = buf;
	node->next = NULL;
	return (1);
}

static int	create_list(t_gnl_lst **lst, int fd)
{
	char	*buf;
	ssize_t	chars_read;

	while (!find_newline(*lst))
	{
		buf = ft_calloc_gnl(sizeof(char), BUFFER_SIZE + 1);
		if (!buf)
			return (0);
		chars_read = read(fd, buf, BUFFER_SIZE);
		while (chars_read < 0 && errno == EINTR)
			chars_read = read(fd, buf, BUFFER_SIZE);
		if (chars_read > 0 && memchr(buf, '\0', chars_read))
		{
			free(buf);
			errno = EINVAL;
			return (0);
		}
		if (chars_read <= 0 || !ft_lstadd(lst, buf))
		{
			free(buf);
			return (chars_read == 0);
		}
	}
	return (1);
}

char	*get_next_line(int fd)
{
	char	*line;
	char	probe;

	if (fd < 0 || fd >= GNL_FD_LIMIT)
	{
		errno = EBADF;
		return (NULL);
	}
	if (BUFFER_SIZE <= 0)
	{
		errno = EINVAL;
		return (NULL);
	}
	errno = 0;
	if (read(fd, &probe, 0) < 0 || !create_list(&g_lines[fd], fd))
	{
		gnl_clear(fd);
		return (NULL);
	}
	errno = 0;
	if (!g_lines[fd])
		return (NULL);
	line = do_line(g_lines[fd]);
	if (!line)
		gnl_clear(fd);
	else
		prep_nextline(&g_lines[fd]);
	return (line);
}
