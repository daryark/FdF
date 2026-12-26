/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dyarkovs <dyarkovs@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/27 03:40:35 by dyarkovs          #+#    #+#             */
/*   Updated: 2024/05/03 04:09:57 by dyarkovs         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../fdf.h"

// go to first window px and move it to px: pass rows before
// needed line +  pxs' inside line. fill the px with color;
void	my_mlx_pixel_put(t_img *img, int x, int y, int color)
{
	char	*dst;

	dst = img->addr + (y * img->len + x * (img->bpp / 8));
	*(unsigned int *)dst = color;
}

void	redraw_img(t_fdf *fdf)
{
	reset_map(fdf);
	transform_map(fdf);
	center_map(fdf);
	img_put(fdf);
}

static void	draw_map(t_fdf *fdf)
{
	int	i;
	int	j;

	i = -1;
	while (++i < fdf->height)
	{
		j = -1;
		while (++j < fdf->width)
		{
			if (j + 1 < fdf->width
				&& fdf->map[i][j].color != (unsigned int)(-1)
				&& fdf->map[i][j + 1].color != (unsigned int)(-1))
				draw_line_algorithm(fdf->map[i][j], \
					fdf->map[i][j + 1], fdf);
			if (i + 1 < fdf->height
				&& fdf->map[i][j].color != (unsigned int)(-1)
				&& fdf->map[i + 1][j].color != (unsigned int)(-1))
				draw_line_algorithm(fdf->map[i][j], fdf->map[i + 1][j], fdf);
		}
	}
}

static int	present_frame(t_fdf *fdf)
{
	mlx_put_image_to_window(fdf->mlx, fdf->window, fdf->img->img, fdf->menu_w, 0);
	menu_put(fdf);
	warning_put(fdf);
	mlx_do_sync(fdf->mlx);
	return (0);
}

static int	expose_window(t_fdf *fdf)
{
	fdf->shown_menu = NULL;
	return (present_frame(fdf));
}

static void	init_image(t_fdf *fdf)
{
	fdf->img = malloc(sizeof(t_img));
	if (is_alloc_err_cleaner(fdf->img, fdf))
		exit(write(2, "Alloc error in the process\n", 27));
	fdf->img->img = mlx_new_image(fdf->mlx, fdf->canvas_w, fdf->win_h);
	if (is_alloc_err_cleaner(fdf->img->img, fdf))
		exit(write(2, "Alloc error in the process\n", 27));
	fdf->img->addr = mlx_get_data_addr(fdf->img->img, &fdf->img->bpp, \
	&fdf->img->len, &fdf->img->endian);
}

void	img_put(t_fdf *fdf)
{
	if (!fdf->img)
		init_image(fdf);
	memset(fdf->img->addr, 0, (size_t)fdf->img->len * fdf->win_h);
	if (fdf->pressed.vector)
		print_center_vector_helper(fdf);
	if (!map_out_of_win(fdf))
		draw_map(fdf);
	present_frame(fdf);
}

int	show_in_window(t_fdf *fdf)
{
	fdf->window = mlx_new_window(fdf->mlx, fdf->win_w, fdf->win_h, "FdF");
	if (is_alloc_err_cleaner(fdf->window, fdf))
		return (0);
	img_put(fdf);
	mlx_expose_hook(fdf->window, expose_window, fdf);
	mlx_mouse_hook(fdf->window, mouse_click_hook, fdf);
	mlx_hook(fdf->window, DESTROY_NOTIFY, NOEVENT_MASK, close_event, fdf);
	mlx_hook(fdf->window, KEY_PRESS, KEY_PRESS_MASK, key_press_hook, fdf);
	mlx_hook(fdf->window, KEY_RELEASE, KEY_RELEASE_MASK, key_release_hook, fdf);
	mlx_loop_hook(fdf->mlx, autorotate_event, fdf);
	mlx_loop(fdf->mlx);
	return (1);
}
