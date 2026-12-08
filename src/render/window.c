/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 02:34:07 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/08 20:27:06 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	app_init(t_app *app)
{
	app->width = WINDOW_WIDTH_DEFAULT;
	app->height = WINDOW_HEIGHT_DEFAULT;
	app->preview_step = PREVIEW_STEP_DEFAULT;
	app->show_help = 0;
	app->movement_target = MOVE_TARGET_CAMERA;
	app->selected = NULL;
	app->mlx = mlx_init(app->width, app->height, "miniRT", true);
	if (!app->mlx)
		return (parse_error("mlx: init failed"));
	app->img = mlx_new_image(app->mlx, app->width, app->height);
	if (!app->img)
		return (parse_error("mlx: image creation failed"));
	if (mlx_image_to_window(app->mlx, app->img, 0, 0) < 0)
		return (parse_error("mlx: image display failed"));
	return (1);
}

void	app_destroy(t_app *app)
{
	if (app->mlx)
		mlx_terminate(app->mlx);
	scene_free(&app->scene);
}

void	put_pixel(mlx_image_t *img, int x, int y, int color)
{
	if (x < 0 || (uint32_t)x >= img->width
		|| y < 0 || (uint32_t)y >= img->height)
		return ;
	mlx_put_pixel(img, (uint32_t)x, (uint32_t)y, (uint32_t)color);
}
