/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_element.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 16:28:51 by abecucci          #+#    #+#             */
/*   Updated: 2026/10/21 16:28:54 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

int	parse_ambient(char **t, t_scene *sc)
{
	if (sc->has_ambient)
		return (parse_error("ambient: declared twice"));
	if (count_tokens(t) != 3)
		return (parse_error("ambient: wrong number of fields"));
	if (!parse_ranged(t[1], &sc->ambient.ratio, 0.0, 1.0))
		return (parse_error("ambient: ratio must be in [0,1]"));
	if (!parse_color(t[2], &sc->ambient.color))
		return (parse_error("ambient: color must be R,G,B in [0,255]"));
	sc->has_ambient = 1;
	return (1);
}

int	parse_camera(char **t, t_scene *sc)
{
	if (sc->has_camera)
		return (parse_error("camera: declared twice"));
	if (count_tokens(t) != 4)
		return (parse_error("camera: wrong number of fields"));
	if (!parse_vec3(t[1], &sc->camera.pos))
		return (parse_error("camera: invalid position"));
	if (!parse_dir(t[2], &sc->camera.dir))
		return (parse_error("camera: invalid orientation vector"));
	if (!parse_ranged(t[3], &sc->camera.fov, EPSILON, 180.0 - EPSILON))
		return (parse_error("camera: fov must be in (0,180)"));
	sc->has_camera = 1;
	return (1);
}

int	parse_light(char **t, t_scene *sc)
{
	int	n;

	n = count_tokens(t);
	if (sc->has_light)
		return (parse_error("light: declared twice"));
	if (n != 3 && n != 4)
		return (parse_error("light: wrong number of fields"));
	if (!parse_vec3(t[1], &sc->light.pos))
		return (parse_error("light: invalid position"));
	if (!parse_ranged(t[2], &sc->light.ratio, 0.0, 1.0))
		return (parse_error("light: ratio must be in [0,1]"));
	sc->light.color = vec_new(1.0, 1.0, 1.0);
	if (n == 4 && !parse_color(t[3], &sc->light.color))
		return (parse_error("light: color must be R,G,B in [0,255]"));
	sc->has_light = 1;
	return (1);
}
