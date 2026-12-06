/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lighting.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 17:53:21 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/06 14:23:48 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

// check if the point is in shadow by another object interposed to the light
// source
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
	n = get_normal_object(obj, p, ray);
	light = vec_scale(sc->ambient.color, sc->ambient.ratio);
	diff = diffuse_factor(sc, p, n);
	light = vec_add(light, vec_new(diff, diff, diff));
	return (vec_mul(obj->color, light));
}

/*
 * LIGHTING A POINT
 *
 * 1. Use the camera ray and distance t to find the hit point.
 * 2. Calculate the surface normal, oriented towards the camera.
 * 3. Calculate ambient light: ambient color * intensity.
 * 4. Calculate the direction from the hit point towards the light.
 * 5. Compare the light direction with the normal:
 *    - if the light is behind the surface, diffuse light is zero;
 *    - otherwise, check whether an object blocks the light.
 * 6. Cast a shadow ray from the hit point towards the light:
 *    - if it hits an object before the light, the point is in shadow;
 *    - otherwise, calculate diffuse light using the angle and
 *      the light intensity.
 * 7. Add ambient and diffuse light; diffuse light is white here.
 * 8. Multiply the total light by the object color, channel by channel,
 *    and return the resulting color.
 *
 * Points in shadow receive only ambient light. The light's color is
 * not used, and distance does not attenuate the diffuse light.
 */
