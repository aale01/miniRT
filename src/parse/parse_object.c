/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_object.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 16:29:20 by abecucci          #+#    #+#             */
/*   Updated: 2026/10/21 16:29:23 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

int	parse_sphere(char **t, t_scene *sc)
{
	t_object	*o;

	if (count_tokens(t) != 4)
		return (parse_error("sphere: wrong number of fields"));
	o = object_new(SPHERE);
	if (!o)
		return (parse_error("memory allocation failed"));
	if (!parse_vec3(t[1], &o->center))
		return (obj_fail(o, "sphere: invalid center"));
	if (!parse_positive(t[2], &o->radius))
		return (obj_fail(o, "sphere: diameter must be > 0"));
	if (!parse_color(t[3], &o->color))
		return (obj_fail(o, "sphere: invalid color"));
	o->radius /= 2.0;
	object_add(&sc->objects, o);
	return (1);
}

int	parse_plane(char **t, t_scene *sc)
{
	t_object	*o;

	if (count_tokens(t) != 4)
		return (parse_error("plane: wrong number of fields"));
	o = object_new(PLANE);
	if (!o)
		return (parse_error("memory allocation failed"));
	if (!parse_vec3(t[1], &o->center))
		return (obj_fail(o, "plane: invalid point"));
	if (!parse_dir(t[2], &o->axis))
		return (obj_fail(o, "plane: invalid normal vector"));
	if (!parse_color(t[3], &o->color))
		return (obj_fail(o, "plane: invalid color"));
	object_add(&sc->objects, o);
	return (1);
}

int	parse_cylinder(char **t, t_scene *sc)
{
	t_object	*o;

	if (count_tokens(t) != 6)
		return (parse_error("cylinder: wrong number of fields"));
	o = object_new(CYLINDER);
	if (!o)
		return (parse_error("memory allocation failed"));
	if (!parse_vec3(t[1], &o->center) || !parse_dir(t[2], &o->axis))
		return (obj_fail(o, "cylinder: invalid center or axis"));
	if (!parse_positive(t[3], &o->radius)
		|| !parse_positive(t[4], &o->height))
		return (obj_fail(o, "cylinder: diameter/height must be > 0"));
	if (!parse_color(t[5], &o->color))
		return (obj_fail(o, "cylinder: invalid color"));
	o->radius /= 2.0;
	object_add(&sc->objects, o);
	return (1);
}
