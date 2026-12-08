/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_rotate.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 19:15:00 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/08 20:45:33 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	mouse_rotate_begin(t_app *app, int button, int x, int y)
{
	t_ray	ray;
	double	distance;

	app->rotate.object = NULL;
	if (button == MLX_MOUSE_BUTTON_RIGHT)
	{
		ray = get_ray(&app->scene.camera, x, y, app);
		app->rotate.object = find_closest(&app->scene, ray, &distance);
	}
	app->rotate.mouse_x = x;
	app->rotate.mouse_y = y;
	app->rotate.rotating = 1;
	app->rotate.moved = 0;
}

void	mouse_rotate_end(t_app *app)
{
	int	redraw;

	redraw = app->rotate.rotating && app->rotate.moved
		&& (!app->rotate.object || app->rotate.object->type == PLANE
			|| app->rotate.object->type == CYLINDER);
	app->rotate.rotating = 0;
	app->rotate.object = NULL;
	app->rotate.moved = 0;
	if (redraw)
		render_scene(app);
}

static void	rotate_camera(t_app *app, int dx, int dy)
{
	t_camera	*cam;

	cam = &app->scene.camera;
	cam->dir = vec_rotate(cam->dir, cam->up, -dx * ROTATION_SPEED);
	cam->dir = vec_rotate(cam->dir, cam->right, -dy * ROTATION_SPEED);
	cam->dir = vec_norm(cam->dir);
	camera_init(cam, app->width, app->height);
}

static void	rotate_object(t_app *app, int dx, int dy)
{
	t_object	*obj;
	t_camera	*cam;

	obj = app->rotate.object;
	cam = &app->scene.camera;
	obj->axis = vec_rotate(obj->axis, cam->up, dx * ROTATION_SPEED);
	obj->axis = vec_rotate(obj->axis, cam->right, dy * ROTATION_SPEED);
	obj->axis = vec_norm(obj->axis);
}

int	mouse_rotate_update(t_app *app, int x, int y)
{
	int	dx;
	int	dy;

	if (!app->rotate.rotating)
		return (0);
	dx = x - app->rotate.mouse_x;
	dy = y - app->rotate.mouse_y;
	app->rotate.mouse_x = x;
	app->rotate.mouse_y = y;
	if (dx == 0 && dy == 0)
		return (0);
	app->rotate.moved = 1;
	if (!app->rotate.object)
		rotate_camera(app, dx, dy);
	else if (app->rotate.object->type == PLANE
		|| app->rotate.object->type == CYLINDER)
		rotate_object(app, dx, dy);
	else
		return (0);
	render_scene_preview(app);
	return (1);
}
