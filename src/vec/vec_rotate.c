/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec_rotate.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 19:15:00 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/06 19:15:00 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_vec3	vec_rotate(t_vec3 v, t_vec3 axis, double angle)
{
	double	cosine;
	double	sine;

	axis = vec_norm(axis);
	cosine = cos(angle);
	sine = sin(angle);
	return (vec_add(vec_scale(v, cosine),
			vec_add(vec_scale(vec_cross(axis, v), sine),
				vec_scale(axis, vec_dot(axis, v) * (1.0 - cosine)))));
}
