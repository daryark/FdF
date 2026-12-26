/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dyarkovs <dyarkovs@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/25 01:52:44 by dyarkovs          #+#    #+#             */
/*   Updated: 2024/04/26 14:50:59 by dyarkovs         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../fdf.h"

int	open_map(char *file)
{
	struct stat	info;
	int			fd;

	fd = open(file, O_RDONLY | O_NONBLOCK);
	if (fd < 0)
		return (-1);
	if (fstat(fd, &info) == -1 || !S_ISREG(info.st_mode))
	{
		close(fd);
		return (-1);
	}
	return (fd);
}

int	init_map(t_fdf *fdf)
{
	int	i;
	int	j;

	fdf->map = calloc(fdf->height, sizeof(t_map *));
	if (!fdf->map)
		return (0);
	i = -1;
	while (++i < fdf->height)
	{
		fdf->map[i] = calloc(fdf->width, sizeof(t_map));
		if (!fdf->map[i])
			return (0);
		j = -1;
		while (++j < fdf->width)
			fdf->map[i][j] = (t_map){.x = j, .y = i, .color = (unsigned int)-1};
	}
	return (1);
}

void	fill_point(char *str_point, t_fdf *fdf, int x, int y)
{
	char	*comma;

	comma = strchr(str_point, ',');
	fdf->map[y][x].val = strtol(str_point, NULL, 10);
	fdf->map[y][x].color = ft_set_color(comma && comma[1] ? comma + 1 : NULL);
}

static int	row_width(char *line)
{
	int	i;
	int	width;

	i = 0;
	width = 0;
	while (line[i] && line[i] != '\r' && line[i] != '\n')
	{
		if (line[i] != ' ' && line[i] != '\t'
			&& (i == 0 || line[i - 1] == ' ' || line[i - 1] == '\t'))
			width++;
		i++;
	}
	return (width);
}

int	map_size(char *file, t_fdf *fdf)
{
	char	*line;
	int		fd;
	int		width;
	int		ok;

	fd = open_map(file);
	if (fd < 0)
		return (0);
	line = get_next_line(fd);
	while (line)
	{
		width = row_width(line);
		if (width > fdf->width)
			fdf->width = width;
		fdf->height++;
		free(line);
		line = get_next_line(fd);
	}
	ok = (errno == 0 && fdf->width > 0 && fdf->height > 0);
	close(fd);
	return (ok);
}

void	reset_map(t_fdf *fdf)
{
	int		i;
	int		j;

	i = -1;
	while (++i < fdf->height)
	{
		j = -1;
		while (++j < fdf->width)
		{
			fdf->map[i][j].color = fdf->map_orig[i][j].color;
			fdf->map[i][j].val = fdf->map_orig[i][j].val;
			fdf->map[i][j].x = fdf->map_orig[i][j].x;
			fdf->map[i][j].y = fdf->map_orig[i][j].y;
		}
	}
}

int	map_dup(t_fdf *fdf)
{
	int	i;

	fdf->map_orig = calloc(fdf->height, sizeof(t_map *));
	if (!fdf->map_orig)
		return (0);
	i = -1;
	while (++i < fdf->height)
	{
		fdf->map_orig[i] = malloc(sizeof(t_map) * fdf->width);
		if (!fdf->map_orig[i])
			return (0);
		memcpy(fdf->map_orig[i], fdf->map[i], sizeof(t_map) * fdf->width);
	}
	return (1);
}
