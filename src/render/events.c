/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 02:34:57 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/06 22:41:09 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	on_close(t_app *app)
{
	mlx_loop_end(app->mlx);
	return (0);
}

int	on_expose(void *param)
{
	t_app	*app;

	app = (t_app *)param;
	present_scene(app);
	return (0);
}

void	setup_hooks(t_app *app)
{
	mlx_hook(app->win, DestroyNotify, StructureNotifyMask, on_close, app);
	mlx_hook(app->win, KeyPress, KeyPressMask, on_key, app);
	setup_mouse_hooks(app);
	mlx_expose_hook(app->win, on_expose, app);
}
