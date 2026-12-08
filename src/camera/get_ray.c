/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_ray.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 19:49:54 by abecucci          #+#    #+#             */
/*   Updated: 2026/11/23 19:59:05 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_ray	get_ray(t_camera *cam, int x, int y, int width, int height)
{
	t_ray	ray;
	t_vec3	d;
	double	u;
	double	v;

	u = (2.0 * (x + 0.5) / width - 1.0) * cam->half_w;
	v = (1.0 - 2.0 * (y + 0.5) / height) * cam->half_h;
	d = vec_add(cam->dir, vec_scale(cam->right, u));
	d = vec_add(d, vec_scale(cam->up, v));
	ray.origin = cam->pos;
	ray.dir = vec_norm(d);
	return (ray);
}
