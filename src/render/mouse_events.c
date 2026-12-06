/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_events.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 19:15:00 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/06 19:15:00 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static int	on_mouse_press(int button, int x, int y, t_app *app)
{
	t_object	*previous;

	if (button == Button4 || button == Button5)
	{
		if (scene_move_depth(app, button))
			render_scene(app);
	}
	else if (button == Button1)
	{
		mouse_rotate_end(app);
		previous = app->selected;
		mouse_drag_begin(app, x, y);
		if (app->selected != previous)
			present_scene(app);
	}
	else if (button == Button2 || button == Button3)
	{
		mouse_drag_end(app);
		mouse_rotate_begin(app, button, x, y);
	}
	return (0);
}

static int	on_mouse_release(int button, int x, int y, t_app *app)
{
	int	deselected;

	(void)x;
	(void)y;
	if (button == Button1)
		mouse_drag_end(app);
	else if (button == Button2 || button == Button3)
	{
		deselected = (button == Button3 && app->selected
				&& app->rotate.object == app->selected
				&& !app->rotate.moved);
		if (deselected)
			app->selected = NULL;
		mouse_rotate_end(app);
		if (deselected)
			present_scene(app);
	}
	return (0);
}

static int	on_mouse_motion(int x, int y, t_app *app)
{
	if (mouse_drag_update(app, x, y))
		return (0);
	mouse_rotate_update(app, x, y);
	return (0);
}

void	setup_mouse_hooks(t_app *app)
{
	mlx_hook(app->win, ButtonPress, ButtonPressMask, on_mouse_press, app);
	mlx_hook(app->win, ButtonRelease, ButtonReleaseMask, on_mouse_release, app);
	mlx_hook(app->win, MotionNotify, PointerMotionMask, on_mouse_motion, app);
}
