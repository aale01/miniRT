/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersect.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 16:49:12 by abecucci          #+#    #+#             */
/*   Updated: 2026/11/24 17:45:58 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef INTERSECT_H
# define INTERSECT_H

# include "structs.h"

double		hit_sphere(t_object *sp, t_ray ray);
double		hit_plane(t_object *pl, t_ray ray);
double		hit_object(t_object *obj, t_ray ray);
t_object	*find_closest(t_scene *sc, t_ray ray, double *t_min);

#endif //INTERSECT_H
