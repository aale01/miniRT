/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 16:50:29 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/06 15:21:53 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_vec3	trace(t_scene *sc, t_ray ray)
{
	t_object	*obj;
	double		t;

	obj = find_closest(sc, ray, &t);
	if (!obj)
		return (vec_new(0, 0, 0));
	return (shade(sc, obj, ray, t));
}

void	render_scene(t_app *app)
{
	int		x;
	int		y;
	t_ray	ray;

	y = 0;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			ray = get_ray(&app->scene.camera, x, y);
			put_pixel(&app->img, x, y,
				color_to_int(trace(&app->scene, ray)));
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(app->mlx, app->win, app->img.ptr, 0, 0);
}
