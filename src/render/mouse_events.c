/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_events.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 19:17:04 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/08 20:46:59 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void	mouse_release(mouse_key_t button, t_app *app, double x, double y)
{
	(void)x;
	(void)y;
	if (button == MLX_MOUSE_BUTTON_LEFT)
		mouse_drag_end(app);
	else
	{
		mouse_rotate_end(app);
		if (button == MLX_MOUSE_BUTTON_RIGHT && app->selected)
			present_scene(app);
	}
}

static void	mouse_button(mouse_key_t button, action_t action,
	modifier_key_t mods, void *param)
{
	t_app		*app;
	int			x;
	int			y;
	t_object	*previous;

	(void)mods;
	app = param;
	mlx_get_mouse_pos(app->mlx, &x, &y);
	if (action == MLX_PRESS && button == MLX_MOUSE_BUTTON_LEFT)
	{
		mouse_rotate_end(app);
		previous = app->selected;
		mouse_drag_begin(app, x, y);
		if (app->selected != previous)
			present_scene(app);
	}
	else if (action == MLX_RELEASE && button == MLX_MOUSE_BUTTON_LEFT)
		mouse_drag_end(app);
	else if (action == MLX_PRESS && button != MLX_MOUSE_BUTTON_LEFT)
	{
		mouse_drag_end(app);
		mouse_rotate_begin(app, button, x, y);
	}
	else if (action == MLX_RELEASE)
		mouse_release(button, app, x, y);
}

static void	mouse_cursor(double x, double y, void *param)
{
	t_app	*app;

	app = param;
	if (mouse_drag_update(app, (int)x, (int)y))
		return ;
	mouse_rotate_update(app, (int)x, (int)y);
}

static void	mouse_scroll(double x, double y, void *param)
{
	t_app	*app;
	int		button;

	app = param;
	if (y > 0)
		button = 4;
	else
		button = 5;
	(void)x;
	if (y != 0 && scene_move_depth(app, button))
		render_scene(app);
}

void	setup_mouse_hooks(t_app *app)
{
	mlx_mouse_hook(app->mlx, mouse_button, app);
	mlx_cursor_hook(app->mlx, mouse_cursor, app);
	mlx_scroll_hook(app->mlx, mouse_scroll, app);
}
