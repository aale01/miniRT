/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 02:21:29 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/06 15:04:33 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H

# include "structs.h"

int		app_init(t_app *app);
void	app_destroy(t_app *app);
void	put_pixel(mlx_image_t *img, int x, int y, int color);
void	on_close(void *param);
int		on_key(int keycode, t_app *app);

void	setup_hooks(t_app *app);
void	render_scene(t_app *app);
void	render_scene_preview(t_app *app);
void	present_scene(t_app *app);
t_vec3	trace(t_scene *sc, t_ray ray);
void	camera_init(t_camera *cam, int width, int height);
t_ray	get_ray(t_camera *cam, int x, int y, int width, int height);
int		color_to_int(t_vec3 c);
t_vec3	shade(t_scene *sc, t_object *obj, t_ray ray, double t);
void	setup_mouse_hooks(t_app *app);
int		mouse_drag_begin(t_app *app, int x, int y);
void	mouse_drag_end(t_app *app);
int		mouse_drag_update(t_app *app, int x, int y);
void	mouse_rotate_begin(t_app *app, int button, int x, int y);
void	mouse_rotate_end(t_app *app);
int		mouse_rotate_update(t_app *app, int x, int y);
int		scene_move_key(t_app *app, int keycode);
int		scene_move_depth(t_app *app, int button);
int		object_resize_key(t_app *app, int keycode);
void	show_selected_object(t_app *app, int y);

#endif //RENDER_H
