/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dyarkovs <dyarkovs@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/02 23:28:02 by dyarkovs          #+#    #+#             */
/*   Updated: 2024/04/03 00:13:57 by dyarkovs         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../fdf.h"

static void	scale_pixels(t_img *dst, t_img *src, t_fdf *fdf, int w, int h)
{
	int		x;
	int		y;
	int		bytes;
	char	*src_row;
	char	*dst_row;

	bytes = dst->bpp / 8;
	y = 0;
	while (y < fdf->menu_h)
	{
		src_row = src->addr + (y * h / fdf->menu_h) * src->len;
		dst_row = dst->addr + y * dst->len;
		x = 0;
		while (x < fdf->menu_w)
		{
			ft_memcpy(dst_row + x * bytes,
				src_row + (x * w / fdf->menu_w) * bytes, bytes);
			x++;
		}
		y++;
	}
}

static void	*load_menu(t_fdf *fdf, char *path)
{
	t_img	src;
	t_img	dst;
	int		w;
	int		h;

	src.img = mlx_xpm_file_to_image(fdf->mlx, path, &w, &h);
	if (!src.img || (w == fdf->menu_w && h == fdf->menu_h))
		return (src.img);
	dst.img = mlx_new_image(fdf->mlx, fdf->menu_w, fdf->menu_h);
	if (dst.img)
	{
		src.addr = mlx_get_data_addr(src.img, &src.bpp, &src.len, &src.endian);
		dst.addr = mlx_get_data_addr(dst.img, &dst.bpp, &dst.len, &dst.endian);
		if (src.bpp == dst.bpp && src.endian == dst.endian)
			scale_pixels(&dst, &src, fdf, w, h);
		else
		{
			mlx_destroy_image(fdf->mlx, dst.img);
			dst.img = NULL;
		}
	}
	mlx_destroy_image(fdf->mlx, src.img);
	return (dst.img);
}

#ifdef OSX
static void	put_menu_background(t_fdf *fdf)
{
	t_img	bg;
	int		x;
	int		y;

	if (!fdf->menu_bg)
	{
		bg.img = mlx_new_image(fdf->mlx, fdf->menu_w, fdf->menu_h);
		if (!bg.img)
			return ;
		bg.addr = mlx_get_data_addr(bg.img, &bg.bpp, &bg.len, &bg.endian);
		y = -1;
		while (++y < fdf->menu_h)
		{
			x = -1;
			while (++x < fdf->menu_w)
				my_mlx_pixel_put(&bg, x, y, 0x13191919);
		}
		fdf->menu_bg = bg.img;
	}
	mlx_put_image_to_window(fdf->mlx, fdf->window, fdf->menu_bg, 0, 0);
}
#endif

void	menu_put(t_fdf *fdf)
{
	static char	*paths[] = {"./extras/ort_voff.xpm", "./extras/ort_von.xpm",
		"./extras/iso_voff.xpm", "./extras/iso_von.xpm"};
	int			index;
	void		*image;

	index = 2 * fdf->pressed.iso + fdf->pressed.vector;
	if (!fdf->menu_images[index])
		fdf->menu_images[index] = load_menu(fdf, paths[index]);
	image = fdf->menu_images[index];
	if (image && image != fdf->shown_menu)
	{
#ifdef OSX
		put_menu_background(fdf);
#endif
		mlx_put_image_to_window(fdf->mlx, fdf->window, image, 0, 0);
		fdf->shown_menu = image;
	}
}

void	menu_destroy(t_fdf *fdf)
{
	int	index;

	index = 0;
	while (index < 4)
	{
		if (fdf->menu_images[index])
			mlx_destroy_image(fdf->mlx, fdf->menu_images[index]);
		index++;
	}
	if (fdf->menu_bg)
		mlx_destroy_image(fdf->mlx, fdf->menu_bg);
}
