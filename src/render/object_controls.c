/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   object_controls.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 20:45:00 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/06 20:45:00 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static double	size_delta(int keycode, int decrease_key, int increase_key)
{
	if (keycode == decrease_key)
		return (-OBJECT_SIZE_STEP);
	if (keycode == increase_key)
		return (OBJECT_SIZE_STEP);
	return (0.0);
}

static int	resize_radius(t_object *obj, int keycode)
{
	double	delta;

	if (obj->type != SPHERE && obj->type != CYLINDER)
		return (0);
	delta = size_delta(keycode, KEY_RADIUS_DOWN, KEY_RADIUS_UP);
	if (delta == 0.0 || obj->radius + delta < OBJECT_SIZE_MIN)
		return (0);
	obj->radius += delta;
	return (1);
}

static int	resize_height(t_object *obj, int keycode)
{
	double	delta;

	if (obj->type != CYLINDER)
		return (0);
	delta = size_delta(keycode, KEY_HEIGHT_DOWN, KEY_HEIGHT_UP);
	if (delta == 0.0 || obj->height + delta < OBJECT_SIZE_MIN)
		return (0);
	obj->height += delta;
	return (1);
}

int	object_resize_key(t_app *app, int keycode)
{
	if (!app->selected)
		return (0);
	if (resize_radius(app->selected, keycode))
		return (1);
	return (resize_height(app->selected, keycode));
}

void	show_selected_object(t_app *app, int y)
{
	char	*label;

	label = "Selected: none";
	if (app->selected && app->selected->type == SPHERE)
		label = "Selected: sphere";
	else if (app->selected && app->selected->type == CYLINDER)
		label = "Selected: cylinder";
	else if (app->selected && app->selected->type == PLANE)
		label = "Selected: plane";
	if (app->text_count < 48)
		app->text[app->text_count++] = mlx_put_string(app->mlx, label, 17, y + 1);
	if (app->text_count < 48)
		app->text[app->text_count++] = mlx_put_string(app->mlx, label, 16, y);
}
