/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cylinder_body.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 14:00:22 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/06 14:00:51 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static t_vec3	reject(t_vec3 v, t_vec3 axis)
{
	return (vec_sub(v, vec_scale(axis, vec_dot(v, axis))));
}

static int	solve_body(t_object *cy, t_ray ray, double t[2])
{
	t_vec3	d;
	t_vec3	o;
	double	a;
	double	half_b;
	double	disc;

	d = reject(ray.dir, cy->axis);
	o = reject(vec_sub(ray.origin, cy->center), cy->axis);
	a = vec_dot(d, d);
	half_b = vec_dot(d, o);
	disc = half_b * half_b
		- a * (vec_dot(o, o) - cy->radius * cy->radius);
	if (a < EPSILON || disc < 0.0)
		return (0);
	t[0] = (-half_b - sqrt(disc)) / a;
	t[1] = (-half_b + sqrt(disc)) / a;
	return (1);
}

static int	in_height(t_object *cy, t_ray ray, double t)
{
	t_vec3	p;

	if (t < EPSILON)
		return (0);
	p = vec_add(ray.origin, vec_scale(ray.dir, t));
	p = vec_sub(p, cy->center);
	return (fabs(vec_dot(p, cy->axis)) <= cy->height / 2.0);
}

double	hit_body(t_object *cy, t_ray ray)
{
	double	t[2];

	if (!solve_body(cy, ray, t))
		return (-1.0);
	if (in_height(cy, ray, t[0]))
		return (t[0]);
	if (in_height(cy, ray, t[1]))
		return (t[1]);
	return (-1.0);
}
