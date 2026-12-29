/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   isometric.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dyarkovs <dyarkovs@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/19 22:14:17 by dyarkovs          #+#    #+#             */
/*   Updated: 2024/04/26 00:58:54 by dyarkovs         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../fdf.h"

static void	angles_to_rad(float *a_x, float *a_y, float *a_z)
{
	*a_x = *a_x * M_PI / 180.0;
	*a_y = *a_y * M_PI / 180.0;
	*a_z = *a_z * M_PI / 180.0;
}

static void	do_iso_one_axis(t_map *p, float mat[3][3])
{
	float	tmpx;
	float	tmpy;
	float	tmpz;

	tmpx = p->x;
	tmpy = p->y;
	tmpz = p->val;
	p->x = tmpx * mat[0][0] + tmpy * mat[0][1] + tmpz * mat[0][2];
	p->y = tmpx * mat[1][0] + tmpy * mat[1][1] + tmpz * mat[1][2];
	p->val = tmpx * mat[2][0] + tmpy * mat[2][1] + tmpz * mat[2][2];
}

void	prepare_rotation(t_fdf *fdf)
{
	float	a_x;
	float	a_y;
	float	a_z;

	a_x = fdf->angle_x;
	a_y = fdf->angle_y;
	a_z = fdf->angle_z;
	if (fdf->pressed.ortho)
	{
		a_x = fdf->ortho_x;
		a_y = fdf->ortho_y;
		a_z = 0;
	}
	angles_to_rad(&a_x, &a_y, &a_z);
	fdf->rotation_sin[0] = sin(a_x);
	fdf->rotation_sin[1] = sin(a_y);
	fdf->rotation_sin[2] = sin(a_z);
	fdf->rotation_cos[0] = cos(a_x);
	fdf->rotation_cos[1] = cos(a_y);
	fdf->rotation_cos[2] = cos(a_z);
}

static void	project_ortho(t_map *p, const float *s, const float *c)
{
	float	screen_y;

	// Spin the flat X/Z view, then tilt it around the horizontal screen axis.
	screen_y = p->x * s[1] - p->val * c[1];
	p->x = p->x * c[1] + p->val * s[1];
	p->y = screen_y * c[0];
	p->val = screen_y * s[0];
}

void	do_isometric(t_map *p, t_fdf *fdf)
{
	float	*s;
	float	*c;

	s = fdf->rotation_sin;
	c = fdf->rotation_cos;
	if (fdf->pressed.ortho)
	{
		project_ortho(p, s, c);
		return ;
	}
	do_iso_one_axis(p, (float [3][3]){{1, 0, 0},
		{0, c[0], -s[0]}, {0, s[0], c[0]}});
	do_iso_one_axis(p, (float [3][3]){{c[1], 0, s[1]},
		{0, 1, 0}, {-s[1], 0, c[1]}});
	do_iso_one_axis(p, (float [3][3]){{c[2], -s[2], 0},
		{s[2], c[2], 0}, {0, 0, 1}});
}
