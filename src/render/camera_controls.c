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

static void	move_camera(t_app *app, t_vec3 direction, double distance)
{
	app->scene.camera.pos = vec_add(app->scene.camera.pos,
		vec_scale(direction, distance));
}

int	camera_move_key(t_app *app, int keycode)
{
	t_camera	*cam;
	double		distance;
	t_vec3		direction;

	cam = &app->scene.camera;
	if (keycode == KEY_LEFT || keycode == KEY_RIGHT)
	{
		direction = cam->right;
		distance = CAMERA_MOVE_STEP * (2 * (keycode == KEY_RIGHT) - 1);
	}
	else if (keycode == KEY_UP || keycode == KEY_DOWN)
	{
		direction = cam->up;
		distance = CAMERA_MOVE_STEP * (2 * (keycode == KEY_UP) - 1);
	}
	else
		return (0);
	move_camera(app, direction, distance);
	return (1);
}

int	camera_move_depth(t_app *app, int button)
{
	double	distance;

	if (button == Button4)
		distance = CAMERA_MOVE_STEP;
	else if (button == Button5)
		distance = -CAMERA_MOVE_STEP;
	else
		return (0);
	move_camera(app, app->scene.camera.dir, distance);
	return (1);
}