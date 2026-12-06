/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_values.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 16:28:33 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/06 15:18:46 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

static int	in_range(double v, double lo, double hi)
{
	return (v >= lo && v <= hi);
}

int	parse_dir(char *s, t_vec3 *out)
{
	if (!parse_vec3(s, out))
		return (0);
	if (!in_range(out->x, -1, 1) || !in_range(out->y, -1, 1)
		|| !in_range(out->z, -1, 1) || vec_len(*out) < EPSILON)
		return (0);
	*out = vec_norm(*out);
	return (1);
}

int	parse_color(char *s, t_vec3 *out)
{
	if (!parse_vec3(s, out))
		return (0);
	if (!in_range(out->x, 0, 255) || !in_range(out->y, 0, 255)
		|| !in_range(out->z, 0, 255))
		return (0);
	*out = vec_scale(*out, 1.0 / 255.0);
	return (1);
}

int	parse_ranged(char *s, double *out, double min, double max)
{
	return (parse_double(s, out) && in_range(*out, min, max));
}

int	parse_positive(char *s, double *out)
{
	return (parse_double(s, out) && *out > EPSILON);
}
