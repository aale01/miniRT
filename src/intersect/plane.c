/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   plane.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 16:48:47 by abecucci          #+#    #+#             */
/*   Updated: 2026/11/24 16:52:07 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

double	hit_plane(t_object *pl, t_ray ray)
{
	double	denom;
	double	t;

	denom = vec_dot(ray.dir, pl->axis);
	if (fabs(denom) < EPSILON)
		return (-1.0);
	t = vec_dot(vec_sub(pl->center, ray.origin), pl->axis) / denom;
	if (t > EPSILON)
		return (t);
	return (-1.0);
}
