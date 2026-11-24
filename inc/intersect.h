/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 16:49:12 by abecucci          #+#    #+#             */
/*   Updated: 2026/11/24 17:52:05 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef INTERSECT_H
# define INTERSECT_H

# include "structs.h"

double		hit_sphere(t_object *sp, t_ray ray);
double		hit_plane(t_object *pl, t_ray ray);
double		hit_object(t_object *obj, t_ray ray);
t_object	*find_closest(t_scene *sc, t_ray ray, double *t_min);
t_vec3		get_normal(t_object *obj, t_vec3 p, t_ray ray);

#endif //INTERSECT_H
