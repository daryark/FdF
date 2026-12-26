/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   px_position.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dyarkovs <dyarkovs@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/04 12:15:04 by dyarkovs          #+#    #+#             */
/*   Updated: 2024/04/26 13:49:05 by dyarkovs         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../fdf.h"

void	adjust_zoom(t_fdf *fdf)
{
	float	potential_zoom_x;
	float	potential_zoom_y;

	find_map_edges(fdf);
	if (fdf->edge.real_w == 0 && fdf->edge.real_h == 0)
		return ;
	potential_zoom_x = INFINITY;
	potential_zoom_y = INFINITY;
	if (fdf->edge.real_w > 0)
		potential_zoom_x = (fdf->canvas_w - PADDING * 2) / fdf->edge.real_w;
	if (fdf->edge.real_h > 0)
		potential_zoom_y = (fdf->win_h - PADDING * 2) / fdf->edge.real_h;
	if (potential_zoom_x < potential_zoom_y)
		fdf->zoom *= potential_zoom_x;
	else
		fdf->zoom *= potential_zoom_y;
	if (fdf->zoom < 0)
	{
		fputs("Error calculating zoom\n", stderr);
		clean_all(fdf);
		exit(EXIT_FAILURE);
	}
}

void	transform_point(t_map *p, t_fdf *fdf)
{
	p->val *= fdf->z_coef;
	make_zoom(p, fdf->zoom);
	do_isometric(p, fdf);
}

void	transform_map(t_fdf *fdf)
{
	int	i;
	int	j;

	prepare_rotation(fdf);
	i = -1;
	while (++i < fdf->height)
	{
		j = -1;
		while (++j < fdf->width)
			transform_point(&fdf->map[i][j], fdf);
	}
}

void	zoom_map_to_win_size(t_fdf *fdf)
{
	adjust_zoom(fdf);
	reset_map(fdf);
	transform_map(fdf);
}

void	center_map(t_fdf *fdf)
{
	int	i;
	int	j;

	calc_offset(fdf);
	i = -1;
	while (++i < fdf->height)
	{
		j = -1;
		while (++j < fdf->width)
			set_offset(&fdf->map[i][j], fdf);
	}
}
