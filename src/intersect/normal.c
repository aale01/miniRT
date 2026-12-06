/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   normal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 17:52:34 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/06 14:20:55 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_vec3	get_normal_object(t_object *obj, t_vec3 p, t_ray ray)
{
	t_vec3	n;

	if (obj->type == SPHERE)
		n = vec_norm(vec_sub(p, obj->center));
	else if (obj->type == CYLINDER)
		n = cylinder_normal(obj, p);
	else if (obj->type == PLANE)
		n = obj->axis;
	else
		n = obj->axis;
	if (vec_dot(n, ray.dir) > 0.0)
		n = vec_scale(n, -1.0);
	return (n);
}
