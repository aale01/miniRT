/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_camera.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 19:48:11 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/04 20:29:12 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	camera_init(t_camera *cam)
{
	t_vec3	world_up;

	world_up = vec_new(0, 1, 0);
	if (fabs(cam->dir.y) > 1.0 - EPSILON)
		world_up = vec_new(0, 0, 1);
	cam->right = vec_norm(vec_cross(world_up, cam->dir));
	cam->up = vec_cross(cam->dir, cam->right);
	cam->half_w = tan((cam->fov / 2) * M_PI / 180.0);
	cam->half_h = cam->half_w * (double)HEIGHT / (double)WIDTH;
}
