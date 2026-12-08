/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keyboard_events.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 22:40:45 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/06 22:41:05 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void	adjust_preview_step(t_app *app, int keycode)
{
	int	previous_step;

	previous_step = app->preview_step;
	if (keycode == KEY_PREVIEW_STEP_DOWN
		&& app->preview_step > PREVIEW_STEP_MIN)
		app->preview_step--;
	else if (keycode == KEY_PREVIEW_STEP_UP
		&& app->preview_step < PREVIEW_STEP_MAX)
		app->preview_step++;
	else
		return ;
	if (previous_step == app->preview_step)
		return ;
	if (app->drag.dragging || app->rotate.rotating)
		render_scene_preview(app);
	present_scene(app);
}

static void	toggle_move_target(t_app *app, t_move_target target)
{
	if (app->movement_target == target)
		app->movement_target = MOVE_TARGET_NONE;
	else if (app->movement_target == MOVE_TARGET_NONE)
		app->movement_target = target;
	else
		return ;
	present_scene(app);
}

int	on_key(int keycode, t_app *app)
{
	if (keycode == MLX_KEY_ESCAPE)
		on_close(app);
	else if (keycode == KEY_MOVE_LIGHT && app->scene.has_light)
		toggle_move_target(app, MOVE_TARGET_LIGHT);
	else if (keycode == KEY_MOVE_CAMERA)
		toggle_move_target(app, MOVE_TARGET_CAMERA);
	else if (keycode == KEY_HELP)
	{
		app->show_help = !app->show_help;
		present_scene(app);
	}
	else if (scene_move_key(app, keycode) || object_resize_key(app, keycode))
		render_scene(app);
	else
		adjust_preview_step(app, keycode);
	return (0);
}
