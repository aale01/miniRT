/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_preview.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 19:20:00 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/08 20:11:31 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static int	clamp_sample(int coordinate, int limit)
{
	if (coordinate >= limit)
		return (limit - 1);
	return (coordinate);
}

static void	fill_preview_block(t_app *app, int x, int y, int color)
{
	int	block_x;
	int	block_y;

	block_y = y;
	while (block_y < y + app->preview_step && block_y < app->height)
	{
		block_x = x;
		while (block_x < x + app->preview_step && block_x < app->width)
			put_pixel(app->img, block_x++, block_y, color);
		block_y++;
	}
}

static void	render_preview_row(t_app *app, int y)
{
	t_ray	ray;
	int		x;
	int		color;
	int		step;

	step = app->preview_step;
	x = 0;
	while (x < app->width)
	{
		ray = get_ray(&app->scene.camera,
				clamp_sample(x + step / 2, app->width),
				clamp_sample(y + step / 2, app->height), app->width, app->height);
		color = color_to_int(trace(&app->scene, ray));
		fill_preview_block(app, x, y, color);
		x += step;
	}
}

static void	render_preview(t_app *app)
{
	int	y;

	y = 0;
	while (y < app->height)
	{
		render_preview_row(app, y);
		y += app->preview_step;
	}
}

void	render_scene_preview(t_app *app)
{
	render_preview(app);
	present_scene(app);
}
