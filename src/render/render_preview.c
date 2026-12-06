/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_preview.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 19:20:00 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/06 19:20:00 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void	fill_preview_block(t_img *img, int x, int y, int color, int step)
{
	int	block_x;
	int	block_y;

	block_y = y;
	while (block_y < y + step && block_y < HEIGHT)
	{
		block_x = x;
		while (block_x < x + step && block_x < WIDTH)
			put_pixel(img, block_x++, block_y, color);
		block_y++;
	}
}

static void	render_preview_row(t_app *app, int y)
{
	t_ray	ray;
	int		x;
	int		sample_x;
	int		sample_y;
	int		color;
	int		step;

	step = app->preview_step;
	x = 0;
	sample_y = y + step / 2;
	if (sample_y >= HEIGHT)
		sample_y = HEIGHT - 1;
	while (x < WIDTH)
	{
		sample_x = x + step / 2;
		if (sample_x >= WIDTH)
			sample_x = WIDTH - 1;
		ray = get_ray(&app->scene.camera, sample_x, sample_y);
		color = color_to_int(trace(&app->scene, ray));
		fill_preview_block(&app->img, x, y, color, step);
		x += step;
	}
}

static void	render_preview(t_app *app)
{
	int	y;

	y = 0;
	while (y < HEIGHT)
	{
		render_preview_row(app, y);
		y += app->preview_step;
	}
}

void	render_scene_preview(t_app *app)
{
	render_preview(app);
	mlx_put_image_to_window(app->mlx, app->win, app->img.ptr, 0, 0);
}