/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 16:50:07 by abecucci          #+#    #+#             */
/*   Updated: 2026/11/24 17:46:21 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

double	hit_object(t_object *obj, t_ray ray)
{
	if (obj->type == SPHERE)
		return (hit_sphere(obj, ray));
	if (obj->type == PLANE)
		return (hit_plane(obj, ray));
	if (obj->type == CYLINDER)
		return (hit_cylinder(obj, ray));
	return (-1.0);
}

t_object	*find_closest(t_scene *sc, t_ray ray, double *t_min)
{
	t_object	*obj;
	t_object	*best;
	double		t;

	best = NULL;
	*t_min = INFINITY;
	obj = sc->objects;
	while (obj)
	{
		t = hit_object(obj, ray);
		if (t > 0.0 && t < *t_min)
		{
			*t_min = t;
			best = obj;
		}
		obj = obj->next;
	}
	return (best);
}
