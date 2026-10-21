/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 02:21:29 by abecucci          #+#    #+#             */
/*   Updated: 2026/10/21 03:09:09 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H

# define KEY_ESC 65307

typedef struct s_app	t_app;
typedef struct s_img	t_img;

int		app_init(t_app *app);
void	app_destroy(t_app *app);
void	put_pixel(t_img *img, int x, int y, int color);
int		on_close(t_app *app);
int		on_key(int keycode, t_app *app);
int		on_expose(void *param);
void	setup_hooks(t_app *app);
void	render_scene(t_app *app);

#endif //RENDER_H
