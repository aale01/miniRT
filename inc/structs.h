/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   structs.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 21:05:30 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/06 17:18:13 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCTS_H
# define STRUCTS_H

# include "vector3d.h"

typedef enum e_type
{
	SPHERE,
	PLANE,
	CYLINDER
}	t_type;

typedef struct s_ray
{
	t_vec3	origin;
	t_vec3	dir;
}	t_ray;

typedef struct s_object
{
	t_type			type;
	t_vec3			center;
	t_vec3			axis;
	t_vec3			color;	// x = r, y = g, z = b, each in [0,1]
	double			radius;
	double			height;
	struct s_object	*next;
}	t_object;

typedef struct s_ambient
{
	double	ratio;
	t_vec3	color;
}	t_ambient;

typedef struct s_camera
{
	t_vec3	pos;
	t_vec3	dir;
	double	fov;
	t_vec3	right;
	t_vec3	up;
	double	half_w;
	double	half_h;
}	t_camera;

typedef struct s_light
{
	t_vec3	pos;
	double	ratio;
	t_vec3	color;
}	t_light;

typedef struct s_scene
{
	t_ambient	ambient;
	t_camera	camera;
	t_light		light;
	t_object	*objects;
	int			has_ambient;
	int			has_camera;
	int			has_light;
}	t_scene;

typedef struct s_img
{
	void	*ptr;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
}	t_img;

typedef struct s_drag
{
	t_object	*object;
	int			dragging;
	int			moved;
	t_vec3		center;
	t_vec3		point;
}	t_drag;

typedef struct s_rotate
{
	t_object	*object;
	int			rotating;
	int			moved;
	int			mouse_x;
	int			mouse_y;
}	t_rotate;

typedef enum e_move_target
{
	MOVE_TARGET_NONE,
	MOVE_TARGET_CAMERA,
	MOVE_TARGET_LIGHT
}	t_move_target;

typedef struct s_app
{
	void			*mlx;
	void			*win;
	t_img			img;
	t_scene			scene;
	int				preview_step;
	int				show_help;
	t_move_target	movement_target;
	t_object		*selected;
	t_drag			drag;
	t_rotate		rotate;
}	t_app;

#endif //STRUCTS_H
