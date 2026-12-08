/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_camera.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 19:48:11 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/04 21:22:52 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	camera_init(t_camera *cam, int width, int height)
{
	t_vec3	world_up;

	world_up = vec_new(0, 0, 1);
	if (fabs(cam->dir.z) > 1.0 - EPSILON)
		world_up = vec_new(0, 1, 0);
	cam->right = vec_norm(vec_cross(cam->dir, world_up));
	cam->up = vec_cross(cam->right, cam->dir);
	cam->half_w = tan((cam->fov / 2) * M_PI / 180.0);
	cam->half_h = cam->half_w * (double)height / (double)width;
}
