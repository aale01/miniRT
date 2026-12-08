/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_drag.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 18:46:45 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/08 20:11:44 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static int	get_drag_point(t_app *app, int x, int y, t_vec3 *point)
{
	t_ray	ray;
	double	denom;
	double	distance;

	ray = get_ray(&app->scene.camera, x, y, app->width, app->height);
	denom = vec_dot(ray.dir, app->scene.camera.dir);
	if (fabs(denom) < EPSILON)
		return (0);
	distance = vec_dot(vec_sub(app->drag.center, ray.origin),
			app->scene.camera.dir) / denom;
	if (distance < 0.0)
		return (0);
	*point = vec_add(ray.origin, vec_scale(ray.dir, distance));
	return (1);
}

int	mouse_drag_begin(t_app *app, int x, int y)
{
	t_ray	ray;
	double	distance;

	ray = get_ray(&app->scene.camera, x, y, app->width, app->height);
	app->drag.object = find_closest(&app->scene, ray, &distance);
	app->selected = app->drag.object;
	app->drag.dragging = 0;
	app->drag.moved = 0;
	if (!app->drag.object)
		return (0);
	app->drag.center = app->drag.object->center;
	if (!get_drag_point(app, x, y, &app->drag.point))
	{
		app->drag.object = NULL;
		return (0);
	}
	app->drag.dragging = 1;
	return (1);
}

void	mouse_drag_end(t_app *app)
{
	int	redraw;

	redraw = app->drag.dragging && app->drag.moved;
	app->drag.dragging = 0;
	app->drag.object = NULL;
	app->drag.moved = 0;
	if (redraw)
		render_scene(app);
}

int	mouse_drag_update(t_app *app, int x, int y)
{
	t_vec3	point;

	if (!app->drag.dragging || !app->drag.object)
		return (0);
	if (!get_drag_point(app, x, y, &point))
		return (0);
	app->drag.object->center = vec_add(app->drag.center,
			vec_sub(point, app->drag.point));
	app->drag.moved = 1;
	render_scene_preview(app);
	return (1);
}
