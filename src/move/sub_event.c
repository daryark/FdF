/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sub_event.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dyarkovs <dyarkovs@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/20 19:20:14 by dyarkovs          #+#    #+#             */
/*   Updated: 2024/04/26 01:42:52 by dyarkovs         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../fdf.h"

int	is_xyz_key(t_pressed pr)
{
	if (pr.x || pr.z || pr.y)
		return (1);
	return (0);
}

void	move_key_release(t_fdf *fdf, int keycode)
{
	if (keycode == HK_RIGHT)
		fdf->pressed.right = 0;
	else if (keycode == HK_LEFT)
		fdf->pressed.left = 0;
	else if (keycode == HK_UP)
		fdf->pressed.up = 0;
	else if (keycode == HK_DOWN)
		fdf->pressed.down = 0;
}

void	reset_event(t_fdf *fdf)
{
	fdf->pressed.ortho = 0;
	fdf->pressed.iso = 1;
	reset_screen_values(fdf);
	reset_map(fdf);
	transform_map(fdf);
	zoom_map_to_win_size(fdf);
	center_map(fdf);
	img_put(fdf);
}

static void	rotate_elapsed(t_fdf *fdf, float degrees)
{
	int	held_axis;

	held_axis = is_xyz_key(fdf->pressed);
	if (fdf->pressed.x || (!held_axis && fdf->menu_auto_axis == HK_X))
		angle_change(&fdf->angle_x, HK_PLUS, degrees);
	if (fdf->pressed.y || (!held_axis && fdf->menu_auto_axis == HK_Y))
		angle_change(&fdf->angle_y, HK_PLUS, degrees);
	if (fdf->pressed.z || (!held_axis && fdf->menu_auto_axis == HK_Z))
		angle_change(&fdf->angle_z, HK_PLUS, degrees);
}

void	advance_rotation(t_fdf *fdf)
{
	struct timespec	now;
	double			seconds;
	double			elapsed;

	if (!fdf->pressed.r || !fdf->pressed.iso)
	{
		fdf->rotation_tick = 0;
		fdf->rotation_frame = 0;
		return ;
	}
	if (clock_gettime(CLOCK_MONOTONIC, &now) != 0)
		return ;
	seconds = now.tv_sec + now.tv_nsec / 1000000000.0;
	if (fdf->rotation_tick == 0)
		fdf->rotation_frame = seconds;
	else
	{
		elapsed = seconds - fdf->rotation_tick;
		if (elapsed > 0.1)
			elapsed = 0.1;
		rotate_elapsed(fdf, 60.0 * elapsed);
	}
	fdf->rotation_tick = seconds;
}

int	autorotate_event(t_fdf *fdf)
{
	advance_rotation(fdf);
	if (fdf->rotation_tick > 0
		&& fdf->rotation_tick - fdf->rotation_frame >= 1.0 / 30.0)
	{
		fdf->rotation_frame += 1.0 / 30.0;
		if (fdf->rotation_tick - fdf->rotation_frame >= 1.0 / 30.0)
			fdf->rotation_frame = fdf->rotation_tick;
		redraw_img(fdf);
	}
	else
		nanosleep(&(struct timespec){.tv_nsec = 5000000}, NULL);
	return (0);
}
