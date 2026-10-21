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

int	on_key(int keycode, t_app *app)
{
	if (keycode == KEY_ESC)
		on_close(app);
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
	mlx_expose_hook(app->win, on_expose, app);
}
