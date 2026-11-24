/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   normal.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 17:52:34 by abecucci          #+#    #+#             */
/*   Updated: 2026/11/24 17:53:06 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_vec3	get_normal(t_object *obj, t_vec3 p, t_ray ray)
{
	t_vec3	n;

	if (obj->type == SPHERE)
		n = vec_norm(vec_sub(p, obj->center));
	else
		n = obj->axis;
	if (vec_dot(n, ray.dir) > 0.0)
		n = vec_scale(n, -1.0);
	return (n);
}
