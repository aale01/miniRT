/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cylinder.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 14:02:28 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/06 14:17:09 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static double	closest(double a, double b)
{
	if (a < 0.0 || (b >= 0.0 && b < a))
		return (b);
	return (a);
}

static double	hit_cap(t_object *cy, t_ray ray, double offset)
{
	t_vec3	cap;
	t_vec3	p;
	double	denom;
	double	t;

	denom = vec_dot(ray.dir, cy->axis);
	if (fabs(denom) < EPSILON)
		return (-1.0);
	cap = vec_add(cy->center, vec_scale(cy->axis, offset));
	t = vec_dot(vec_sub(cap, ray.origin), cy->axis) / denom;
	if (t < EPSILON)
		return (-1.0);
	p = vec_sub(vec_add(ray.origin, vec_scale(ray.dir, t)), cap);
	if (vec_dot(p, p) > cy->radius * cy->radius)
		return (-1.0);
	return (t);
}

double	hit_cylinder(t_object *cy, t_ray ray)
{
	double	t;

	t = closest(hit_body(cy, ray), hit_cap(cy, ray, cy->height / 2.0));
	return (closest(t, hit_cap(cy, ray, -cy->height / 2.0)));
}

t_vec3	cylinder_normal(t_object *cy, t_vec3 point)
{
	t_vec3	v;
	double	m;

	v = vec_sub(point, cy->center);
	m = vec_dot(v, cy->axis);
	if (m >= cy->height / 2.0 - EPSILON)
		return (cy->axis);
	if (m <= EPSILON - cy->height / 2.0)
		return (vec_scale(cy->axis, -1.0));
	return (vec_norm(vec_sub(v, vec_scale(cy->axis, m))));
}
