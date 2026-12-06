/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 02:34:07 by abecucci          #+#    #+#             */
/*   Updated: 2026/10/21 17:44:31 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	app_init(t_app *app)
{
	app->preview_step = PREVIEW_STEP_DEFAULT;
	app->show_help = 0;
	app->movement_target = MOVE_TARGET_CAMERA;
	app->selected = NULL;
	app->mlx = mlx_init();
	if (!app->mlx)
		return (parse_error("mlx: init failed"));
	app->win = mlx_new_window(app->mlx, WIDTH, HEIGHT, "miniRT");
	if (!app->win)
		return (parse_error("mlx: window creation failed"));
	app->img.ptr = mlx_new_image(app->mlx, WIDTH, HEIGHT);
	if (!app->img.ptr)
		return (parse_error("mlx: image creation failed"));
	app->img.addr = mlx_get_data_addr(app->img.ptr, &app->img.bpp,
			&app->img.line_len, &app->img.endian);
	return (1);
}

void	app_destroy(t_app *app)
{
	if (app->img.ptr)
		mlx_destroy_image(app->mlx, app->img.ptr);
	if (app->win)
		mlx_destroy_window(app->mlx, app->win);
	if (app->mlx)
	{
		mlx_destroy_display(app->mlx);
		free(app->mlx);
	}
	scene_free(&app->scene);
}

void	put_pixel(t_img *img, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT)
		return ;
	dst = img->addr + y * img->line_len + x * (img->bpp / 8);
	*(unsigned int *)dst = color;
}
