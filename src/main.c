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

//if the map is not equal width * hight
//=> not existing node will leave color hex as -1!
void	parse_file(char *file, t_fdf *fdf)
{
	int		i;
	int		j;
	char	*line;
	char	**line_arr;
	int		fd;

	fd = open(file, O_RDONLY);
	if (open_err(fd))
		return ;
	init_map(fdf);
	if (!fdf->map)
		return ;
	i = -1;
	while (fdf->height > ++i)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		line_arr = ft_split(line, ' ');
		free(line);
		j = -1;
		while (line_arr[++j])
			fill_point(line_arr[j], fdf, j, i);
		free_lines(line_arr);
	}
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
	map_size(file, &fdf);
	parse_file(file, &fdf);
	if (!fdf.map)
		return (1);
	map_dup(&fdf);
	if (!fdf.map_orig)
		return (1);
	map_z_height(&fdf);
	fdf.mlx = mlx_init();
	if (is_alloc_err_cleaner(fdf.mlx, &fdf))
		return (1);
	set_window_size(&fdf);
	fdf.menu_h = minf(MENU_H, fdf.win_h);
	fdf.menu_h = minf(fdf.menu_h, maxf(1, fdf.win_w / 2) * MENU_H / MENU_W);
	fdf.menu_w = maxf(1, MENU_W * fdf.menu_h / MENU_H);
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
	if (argc == 2)
	{
		if (check_map_format(argv[1]))
			exit(ft_printf(RED "Wrong format and/or permissions\n" RE));
		if (ft_process(argv[1]))
			exit(ft_printf(RED "Error in process\n" RE));
	}
	else
		exit(ft_printf(YELLOW "Add file to read from!\n" RE, 2));
	return (0);
}
