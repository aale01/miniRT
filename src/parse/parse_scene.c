/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_scene.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 16:30:18 by abecucci          #+#    #+#             */
/*   Updated: 2026/10/21 16:38:30 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

static int	parse_line(char *line, t_scene *sc)
{
	char	**t;
	int		ok;

	t = ft_split(line, ' ');
	if (!t)
		return (parse_error("memory allocation failed"));
	if (!t[0])
		ok = 1;
	else if (!ft_strncmp(t[0], "A", 2))
		ok = parse_ambient(t, sc);
	else if (!ft_strncmp(t[0], "C", 2))
		ok = parse_camera(t, sc);
	else if (!ft_strncmp(t[0], "L", 2))
		ok = parse_light(t, sc);
	else if (!ft_strncmp(t[0], "sp", 3))
		ok = parse_sphere(t, sc);
	else if (!ft_strncmp(t[0], "pl", 3))
		ok = parse_plane(t, sc);
	else if (!ft_strncmp(t[0], "cy", 3))
		ok = parse_cylinder(t, sc);
	else
		ok = parse_error("unknown element identifier");
	free_tokens(t);
	return (ok);
}

static int	parse_lines(char *content, t_scene *sc)
{
	char	**lines;
	int		i;
	int		ok;

	lines = ft_split(content, '\n');
	if (!lines)
		return (parse_error("memory allocation failed"));
	i = 0;
	ok = 1;
	while (ok && lines[i])
	{
		ok = parse_line(lines[i], sc);
		i++;
	}
	free_tokens(lines);
	return (ok);
}

int	parse_scene(char *path, t_scene *sc)
{
	char	*content;
	int		ok;

	ft_bzero(sc, sizeof(t_scene));
	content = read_scene_file(path);
	if (!content)
		return (0);
	ok = parse_lines(content, sc);
	free(content);
	if (ok && !(sc->has_ambient && sc->has_camera && sc->has_light))
		ok = parse_error("missing A, C or L element");
	if (!ok)
		scene_free(sc);
	return (ok);
}
