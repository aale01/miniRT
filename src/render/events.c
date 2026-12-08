/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 02:34:57 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/08 20:26:46 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	on_close(void *param)
{
	t_app	*app;

	app = param;
	mlx_close_window(app->mlx);
}

static void	key_callback(mlx_key_data_t keydata, void *param)
{
	if (keydata.action == MLX_PRESS)
		on_key(keydata.key, param);
}

static void	resize_callback(int32_t width, int32_t height, void *param)
{
	t_app	*app;

	app = param;
	if (width <= 0 || height <= 0)
		return ;
	if (!mlx_resize_image(app->img, (uint32_t)width, (uint32_t)height))
		return ;
	app->width = width;
	app->height = height;
	camera_init(&app->scene.camera, width, height);
	render_scene(app);
}

void	setup_hooks(t_app *app)
{
	mlx_close_hook(app->mlx, on_close, app);
	mlx_resize_hook(app->mlx, resize_callback, app);
	mlx_key_hook(app->mlx, key_callback, app);
	setup_mouse_hooks(app);
}
