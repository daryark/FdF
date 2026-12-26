/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw_line_algorithm.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dyarkovs <dyarkovs@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/01 18:52:24 by dyarkovs          #+#    #+#             */
/*   Updated: 2024/04/23 19:54:30 by dyarkovs         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../fdf.h"

static void	ft_fswap(float *a, float *b);
static void	swap_points(t_map *a, t_map *b);

static unsigned int	interpolate_color(int i_curr, t_map p0, t_map p1)
{
	float	cur_clr_slope;
	int		r;
	int		g;
	int		b;

	cur_clr_slope = 0.0;
	if (p0.x != p1.x && (int)p0.color != (int)p1.color)
		cur_clr_slope = fminf(1, fmaxf(0, (i_curr - p0.x) / (p1.x - p0.x)));
	r = (int)(((int)p0.color >> 16 & 0xff) + \
		(((int)p1.color >> 16 & 0xff) - ((int)p0.color >> 16 & 0xff)) \
		* cur_clr_slope);
	g = (int)(((int)p0.color >> 8 & 0xff) + (((int)p1.color >> 8 & 0xff) \
		- ((int)p0.color >> 8 & 0xff)) * cur_clr_slope);
	b = (int)(((int)p0.color & 0xff) + (((int)p1.color & 0xff) - \
		((int)p0.color & 0xff)) * cur_clr_slope);
	return ((unsigned int)(r << 16 | g << 8 | b));
}

static void	draw_line_pixels(t_map a, t_map b, t_fdf *fdf, int swap)
{
	int				d_value;
	float			minor;
	float			start;
	float			end;
	unsigned int	cur_clr;
	int				i;

	if (a.x > b.x)
		swap_points(&a, &b);
	if (a.x == b.x)
		return ;
	start = fmaxf(0, floorf(a.x));
	end = fminf(b.x, swap ? fdf->win_h : fdf->canvas_w);
	if (start >= end)
		return ;
	fdf->slope = (float)(b.y - a.y) / (float)(b.x - a.x);
	i = (int)start;
	while (i < end)
	{
		minor = a.y + fdf->slope * (i - a.x);
		if (minor >= 0 && minor < (swap ? fdf->canvas_w : fdf->win_h))
		{
			d_value = (int)minor;
			cur_clr = interpolate_color(i, a, b);
			if (swap)
				my_mlx_pixel_put(fdf->img, d_value, i, cur_clr);
			else
				my_mlx_pixel_put(fdf->img, i, d_value, cur_clr);
		}
		i++;
	}
}

//takes start and end points (a, b)
// point is of struct t_map that has x and y coordinates
void	draw_line_algorithm(t_map a, t_map b, t_fdf *fdf)
{
	if (fabsf(b.x - a.x) < fabsf(b.y - a.y))
	{
		ft_fswap(&a.x, &a.y);
		ft_fswap(&b.x, &b.y);
		draw_line_pixels(a, b, fdf, 1);
	}
	else
		draw_line_pixels(a, b, fdf, 0);
}
//one coordinate is independent(i), other - dependent(d) on first coordinte
// the coordinate which has more dots on the axis is independent.

// if Y is independent, than calculate opposite. (swap coordinates in point 
//(as it is point copy), after - in mlx_pixel_put the dependent value way still 
//"y" by name, but it is actual "x" => so put them in - swaped places)

// if the line goes from rigth to left (backwards on the screen),
// swap start/end points

static void	ft_fswap(float *a, float *b)
{
	float	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

static void	swap_points(t_map *a, t_map *b)
{
	t_map	tmp;

	tmp.color = a->color;
	tmp.val = a->val;
	tmp.x = a->x;
	tmp.y = a->y;
	a->color = b->color;
	a->val = b->val;
	a->x = b->x;
	a->y = b->y;
	b->color = tmp.color;
	b->val = tmp.val;
	b->x = tmp.x;
	b->y = tmp.y;
}
