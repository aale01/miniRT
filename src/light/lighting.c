/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lighting.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 17:53:21 by abecucci          #+#    #+#             */
/*   Updated: 2026/11/24 17:53:45 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static int	in_shadow(t_scene *sc, t_vec3 p, t_vec3 n)
{
	t_ray	ray;
	t_vec3	to_light;
	double	dist;
	double	t;

	to_light = vec_sub(sc->light.pos, p);
	dist = vec_len(to_light);
	if (dist < EPSILON)
		return (0);
	ray.origin = vec_add(p, vec_scale(n, EPSILON));
	ray.dir = vec_scale(to_light, 1.0 / dist);
	return (find_closest(sc, ray, &t) != NULL && t < dist);
}

static double	diffuse_factor(t_scene *sc, t_vec3 p, t_vec3 n)
{
	t_vec3	l;
	double	dot;

	l = vec_norm(vec_sub(sc->light.pos, p));
	dot = vec_dot(n, l);
	if (dot <= 0.0 || in_shadow(sc, p, n))
		return (0.0);
	return (dot * sc->light.ratio);
}

t_vec3	shade(t_scene *sc, t_object *obj, t_ray ray, double t)
{
	t_vec3	p;
	t_vec3	n;
	t_vec3	light;
	double	diff;

	p = vec_add(ray.origin, vec_scale(ray.dir, t));
	n = get_normal(obj, p, ray);
	light = vec_scale(sc->ambient.color, sc->ambient.ratio);
	diff = diffuse_factor(sc, p, n);
	light = vec_add(light, vec_new(diff, diff, diff));
	return (vec_mul(obj->color, light));
}
