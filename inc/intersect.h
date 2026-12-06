/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 16:49:12 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/06 14:22:53 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef INTERSECT_H
# define INTERSECT_H

# include "structs.h"

double		hit_sphere(t_object *sp, t_ray ray);
double		hit_plane(t_object *pl, t_ray ray);
double		hit_cylinder(t_object *cy, t_ray ray);
double		hit_object(t_object *obj, t_ray ray);
t_object	*find_closest(t_scene *sc, t_ray ray, double *t_min);
t_vec3		get_normal_object(t_object *obj, t_vec3 p, t_ray ray);
t_vec3		cylinder_normal(t_object *cy, t_vec3 point);
double		hit_body(t_object *cy, t_ray ray); //cylinder

#endif //INTERSECT_H
