/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 16:26:15 by abecucci          #+#    #+#             */
/*   Updated: 2026/10/21 16:59:10 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include "structs.h"

int			parse_error(char *msg);
int			count_tokens(char **tokens);
void		free_tokens(char **tokens);
int			count_char(char *s, char c);
int			obj_fail(t_object *obj, char *msg);
int			parse_double(char *s, double *out);
int			parse_vec3(char *s, t_vec3 *out);
int			parse_color(char *s, t_vec3 *out);
int			parse_dir(char *s, t_vec3 *out);
int			parse_ranged(char *s, double *out, double min, double max);
int			parse_positive(char *s, double *out);
int			parse_ambient(char **t, t_scene *sc);
int			parse_camera(char **t, t_scene *sc);
int			parse_light(char **t, t_scene *sc);
int			parse_sphere(char **t, t_scene *sc);
int			parse_plane(char **t, t_scene *sc);
int			parse_cylinder(char **t, t_scene *sc);
char		*read_scene_file(char *path);
t_object	*object_new(t_type type);
void		object_add(t_object **head, t_object *obj);
int			parse_scene(char *path, t_scene *sc);
void		scene_free(t_scene *sc);

#endif //PARSER_H
