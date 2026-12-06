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

# define KEY_ESC 65307

// (x, y, z) of the scene.rt -> (x, z, -y) of the renderer

int		app_init(t_app *app);
void	app_destroy(t_app *app);
void	put_pixel(t_img *img, int x, int y, int color);
int		on_close(t_app *app);
int		on_key(int keycode, t_app *app);
int		on_expose(void *param);
void	setup_hooks(t_app *app);
void	render_scene(t_app *app);
t_vec3	trace(t_scene *sc, t_ray ray);
void	camera_init(t_camera *cam);
t_ray	get_ray(t_camera *cam, int x, int y);
int		color_to_int(t_vec3 c);
t_vec3	shade(t_scene *sc, t_object *obj, t_ray ray, double t);

#endif //RENDER_H
