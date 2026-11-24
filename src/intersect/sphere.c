/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sphere.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 16:48:28 by abecucci          #+#    #+#             */
/*   Updated: 2026/11/24 16:48:38 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

double	hit_sphere(t_object *sp, t_ray ray)
{
	t_vec3	oc;
	double	b;
	double	disc;
	double	t;

	oc = vec_sub(ray.origin, sp->center);
	b = vec_dot(ray.dir, oc);
	disc = b * b - (vec_dot(oc, oc) - sp->radius * sp->radius);
	if (disc < 0.0)
		return (-1.0);
	disc = sqrt(disc);
	t = -b - disc;
	if (t > EPSILON)
		return (t);
	t = -b + disc;
	if (t > EPSILON)
		return (t);
	return (-1.0);
}
