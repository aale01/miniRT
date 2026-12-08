/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera_controls.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 19:49:00 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/06 19:49:00 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void	move_target(t_app *app, t_vec3 direction, double distance)
{
	t_vec3	*position;

	position = &app->scene.camera.pos;
	if (app->movement_target == MOVE_TARGET_LIGHT)
		position = &app->scene.light.pos;
	*position = vec_add(*position, vec_scale(direction, distance));
}

int	scene_move_key(t_app *app, int keycode)
{
	t_camera	*cam;
	double		distance;
	t_vec3		direction;

	if (app->movement_target == MOVE_TARGET_NONE)
		return (0);
	cam = &app->scene.camera;
	if (keycode == MLX_KEY_LEFT || keycode == MLX_KEY_RIGHT)
	{
		direction = cam->right;
		distance = CAMERA_MOVE_STEP * (2 * (keycode == MLX_KEY_RIGHT) - 1);
	}
	else if (keycode == MLX_KEY_UP || keycode == MLX_KEY_DOWN)
	{
		direction = cam->up;
		distance = CAMERA_MOVE_STEP * (2 * (keycode == MLX_KEY_UP) - 1);
	}
	else
		return (0);
	move_target(app, direction, distance);
	return (1);
}

int	scene_move_depth(t_app *app, int button)
{
	double	distance;

	if (app->movement_target == MOVE_TARGET_NONE)
		return (0);
	if (button == 4)
		distance = CAMERA_MOVE_STEP;
	else if (button == 5)
		distance = -CAMERA_MOVE_STEP;
	else
		return (0);
	move_target(app, app->scene.camera.dir, distance);
	return (1);
}
