/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 02:34:57 by abecucci          #+#    #+#             */
/*   Updated: 2026/10/21 03:09:09 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	on_close(t_app *app)
{
	mlx_loop_end(app->mlx);
	return (0);
}

static void	adjust_preview_step(t_app *app, int keycode)
{
	if (keycode == KEY_PREVIEW_STEP_DOWN
		&& app->preview_step > PREVIEW_STEP_MIN)
		app->preview_step--;
	else if (keycode == KEY_PREVIEW_STEP_UP
		&& app->preview_step < PREVIEW_STEP_MAX)
		app->preview_step++;
	else
		return ;
	ft_printf("Preview step: %d\n", app->preview_step);
	if (app->drag.dragging || app->rotate.rotating)
		render_scene_preview(app);
	return ;
}

int	on_key(int keycode, t_app *app)
{
	if (keycode == KEY_ESC)
		on_close(app);
	else
		adjust_preview_step(app, keycode);
	return (0);
}

int	on_expose(void *param)
{
	t_app	*app;

	app = (t_app *)param;
	mlx_put_image_to_window(app->mlx, app->win, app->img.ptr, 0, 0);
	return (0);
}

void	setup_hooks(t_app *app)
{
	mlx_hook(app->win, DestroyNotify, StructureNotifyMask, on_close, app);
	mlx_hook(app->win, KeyPress, KeyPressMask, on_key, app);
	setup_mouse_hooks(app);
	mlx_expose_hook(app->win, on_expose, app);
}
