/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 22:21:51 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/06 15:04:59 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static int	to_byte(double v)
{
	if (v < 0.0)
		v = 0.0;
	else if (v > 1.0)
		v = 1.0;
	return ((int)(v * 255.0 + 0.5));
}

int	color_to_int(t_vec3 c)
{
	return (to_byte(c.x) << 24
		| to_byte(c.y) << 16
		| to_byte(c.z) << 8
		| 0xFF);
}
