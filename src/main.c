/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dyarkovs <dyarkovs@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/01/18 22:12:42 by dyarkovs          #+#    #+#             */
/*   Updated: 2024/11/13 23:16:07 by dyarkovs         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fdf.h"

static int	parse_row(char *line, t_fdf *fdf, int row)
{
	char	*end;
	int		col;

	col = 0;
	while (*line)
	{
		while (*line == ' ' || *line == '\t')
			line++;
		if (!*line || *line == '\r' || *line == '\n')
			break ;
		if (col >= fdf->width)
			return (0);
		end = line;
		while (*end && *end != ' ' && *end != '\t'
			&& *end != '\r' && *end != '\n')
			end++;
		if (*end == ' ' || *end == '\t')
			*end++ = '\0';
		else
			*end = '\0';
		fill_point(line, fdf, col++, row);
		line = end;
	}
	return (1);
}

int	parse_file(char *file, t_fdf *fdf)
{
	char	*line;
	int		fd;
	int		row;
	int		ok;

	fd = open_map(file);
	if (fd < 0)
		return (0);
	ok = init_map(fdf);
	row = 0;
	while (ok)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		ok = (row < fdf->height && parse_row(line, fdf, row));
		row++;
		free(line);
	}
	ok = (ok && errno == 0 && row == fdf->height);
	gnl_clear(fd);
	close(fd);
	return (ok);
}

static void	set_window_size(t_fdf *fdf)
{
#ifdef LINUX
	int	screen_w;
	int	screen_h;

	screen_w = 0;
	screen_h = 0;
	mlx_get_screen_size(fdf->mlx, &screen_w, &screen_h);
	if (screen_w > 64 && screen_h > 96)
	{
		fdf->win_w = minf(WIN_W, screen_w - 64);
		fdf->win_h = minf(WIN_H, screen_h - 96);
		return ;
	}
	fdf->win_w = minf(WIN_W, 1280);
	fdf->win_h = minf(WIN_H, 720);
#else
	fdf->win_w = WIN_W;
	fdf->win_h = WIN_H;
#endif
}

int	ft_process(char	*file)
{
	t_fdf	fdf;

	set_default_values(&fdf);
	if (!map_size(file, &fdf) || !parse_file(file, &fdf) || !map_dup(&fdf))
	{
		clean_all(&fdf);
		return (1);
	}
	map_z_height(&fdf);
	fdf.mlx = mlx_init();
	if (is_alloc_err_cleaner(fdf.mlx, &fdf))
		return (1);
	set_window_size(&fdf);
	fdf.menu_h = minf(MENU_H, fdf.win_h);
	fdf.menu_h = minf(fdf.menu_h, maxf(1, fdf.win_w / 2) * MENU_H / MENU_W);
	fdf.menu_w = maxf(1, MENU_W * fdf.menu_h / MENU_H);
	fdf.canvas_w = fdf.win_w - fdf.menu_w;
	transform_map(&fdf);
	zoom_map_to_win_size(&fdf);
	center_map(&fdf);
	if (!show_in_window(&fdf))
		return (1);
	clean_all(&fdf);
	return (0);
}

int	main(int argc, char **argv)
{
	if (argc != 2)
	{
		fputs(YELLOW "Add file to read from!\n" RE, stderr);
		return (EXIT_FAILURE);
	}
	if (check_map_format(argv[1]))
	{
		fputs(RED "Wrong format and/or permissions\n" RE, stderr);
		return (EXIT_FAILURE);
	}
	if (ft_process(argv[1]))
	{
		fputs(RED "Error in process\n" RE, stderr);
		return (EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}
