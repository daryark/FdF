/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dyarkovs <dyarkovs@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/10 23:45:31 by dyarkovs          #+#    #+#             */
/*   Updated: 2024/05/03 03:39:19 by dyarkovs         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../fdf.h"

static int	normalize_keycode(int keycode)
{
#ifdef LINUX
	if (keycode == XK_plus || keycode == XK_KP_Add || keycode == XK_KP_Equal)
		return (HK_PLUS);
	if (keycode == XK_KP_Subtract)
		return (HK_MINUS);
	if (keycode == XK_Cyrillic_che)
		return (HK_X);
	if (keycode == XK_Cyrillic_en)
		return (HK_Y);
	if (keycode == XK_Cyrillic_ya)
		return (HK_Z);
	if (keycode == XK_Cyrillic_ka)
		return (HK_R);
	if (keycode == XK_Cyrillic_sha)
		return (HK_I);
	if (keycode == XK_Cyrillic_shcha)
		return (HK_O);
#endif
	return (keycode);
}

int	key_press_hook(int keycode, t_fdf *fdf)
{
	keycode = normalize_keycode(keycode);
	if (keycode == DESTROY_NOTIFY || keycode == HK_ESC)
		close_event(fdf);
	advance_rotation(fdf);
	if (keycode == HK_I)
		isometric_view_event(fdf);
	else if (keycode == HK_O)
		orthographic_view_event(fdf);
	else if (keycode == HK_DELETE || keycode == HK_ALT_DELETE)
		reset_event(fdf);
	else if (keycode == HK_X)
		fdf->pressed.x = 1;
	else if (keycode == HK_Y)
		fdf->pressed.y = 1;
	else if (keycode == HK_Z)
		fdf->pressed.z = 1;
	else if (keycode == HK_CTRL_L)
		fdf->pressed.ctrl_l = 1;
	if (keycode == HK_R && !fdf->pressed.ctrl_l
		&& fdf->pressed.iso && !is_plus_minus_key(keycode))
	{
		fdf->pressed.r = !fdf->pressed.r;
		fdf->menu_auto_axis = HK_Y;
	}
	if (is_plus_minus_key(keycode) && is_xyz_key(fdf->pressed)
		&& !fdf->pressed.ctrl_l && (fdf->pressed.ortho || !fdf->pressed.r))
		rotate_event(fdf, keycode, 5);
	if (is_plus_minus_key(keycode) && fdf->pressed.ctrl_l
		&& !is_xyz_key(fdf->pressed))
		hight_change_event(fdf, keycode);
	if (is_plus_minus_key(keycode) && !is_xyz_key(fdf->pressed)
		&& !fdf->pressed.ctrl_l)
		zoom_event(fdf, keycode);
	else if (is_move_key(keycode))
		move_event(fdf, keycode);
	return (0);
}

int	key_release_hook(int keycode, t_fdf *fdf)
{
	keycode = normalize_keycode(keycode);
	advance_rotation(fdf);
	if (keycode == HK_Z && fdf->pressed.z)
		fdf->pressed.z = 0;
	else if (keycode == HK_X && fdf->pressed.x)
		fdf->pressed.x = 0;
	else if (keycode == HK_Y && fdf->pressed.y)
		fdf->pressed.y = 0;
	else if (keycode == HK_CTRL_L && fdf->pressed.ctrl_l)
		fdf->pressed.ctrl_l = 0;
	else if (is_move_key(keycode))
		move_key_release(fdf, keycode);
	return (0);
}

static void	menu_move(t_fdf *fdf, int x, int y)
{
	t_pressed	held;
	int			direction;

	held = fdf->pressed;
	if (abs(x - 281) > abs(y - 306))
		direction = (x < 281) ? HK_LEFT : HK_RIGHT;
	else
		direction = (y < 306) ? HK_UP : HK_DOWN;
	move_event(fdf, direction);
	fdf->pressed = held;
}

static int	menu_axis(int x, int first)
{
	if (x < first + 19)
		return (HK_X);
	if (x < first + 49)
		return (HK_Y);
	return (HK_Z);
}

static void	menu_rotate(t_fdf *fdf, int direction)
{
	t_pressed	held;

	if (fdf->pressed.iso && fdf->pressed.r)
		return ;
	held = fdf->pressed;
	fdf->pressed.x = (fdf->menu_axis == HK_X);
	fdf->pressed.y = (fdf->menu_axis == HK_Y);
	fdf->pressed.z = (fdf->menu_axis == HK_Z);
	rotate_event(fdf, direction, 5);
	fdf->pressed = held;
}

static void	menu_command(t_fdf *fdf, int x, int y)
{
	int	direction;

	direction = HK_PLUS;
	if (x >= 283)
		direction = HK_MINUS;
	if (y >= 286 && y <= 326 && x >= 262 && x <= 300)
		menu_move(fdf, x, y);
	else if (x >= 253 && x <= 309 && y >= 339 && y <= 373)
		zoom_event(fdf, direction);
	else if (x >= 253 && x <= 309 && y >= 387 && y <= 421)
		hight_change_event(fdf, direction);
	else if (y >= 434 && y <= 469 && x >= 170 && x <= 249)
		fdf->menu_axis = menu_axis(x, 178);
	else if (y >= 434 && y <= 469 && x >= 253 && x <= 309)
		menu_rotate(fdf, direction);
	else if (fdf->pressed.iso && y >= 483 && y <= 519)
	{
		if (x >= 165 && x <= 205)
			key_press_hook(HK_R, fdf);
		else if (x >= 215 && x <= 305)
		{
			fdf->menu_auto_axis = menu_axis(x, 225);
			fdf->pressed.r = 1;
		}
	}
}

int	mouse_click_hook(int keycode, int x, int y, t_fdf *fdf)
{
	if (keycode == HK_MOUSE_L && x >= 0 && x < fdf->menu_w
		&& y >= 0 && y < fdf->menu_h)
	{
		advance_rotation(fdf);
		x = x * MENU_W / fdf->menu_w;
		y = y * MENU_H / fdf->menu_h;
		if (x >= 34 && x <= 105 && y >= 1166 && y <= 1203)
			reset_event(fdf);
		else if (x >= 220 && x <= 306 && y >= 580 && y <= 613)
			vector_show_event(fdf);
		else if (x >= 33 && x <= 170 && y >= 742 && y <= 775)
			orthographic_view_event(fdf);
		else if (x >= 33 && x <= 130 && y >= 796 && y <= 827)
			isometric_view_event(fdf);
		else
			menu_command(fdf, x, y);
	}
	return (0);
}
