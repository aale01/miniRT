/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_scene_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 16:30:01 by abecucci          #+#    #+#             */
/*   Updated: 2026/10/22 18:42:48 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

static int	has_rt_extension(char *path)
{
	size_t	len;

	len = ft_strlen(path);
	return (len > 3 && ft_strncmp(path + len - 3, ".rt", 4) == SUCCESS);
}

static char	*read_file(int fd)
{
	char	buf[4097];
	char	*content;
	char	*tmp;
	ssize_t	n;

	content = ft_strdup("");
	n = read(fd, buf, 4096);
	while (content && n > 0)
	{
		buf[n] = '\0';
		tmp = ft_strjoin(content, buf);
		free(content);
		content = tmp;
		n = read(fd, buf, 4096);
	}
	if (n < 0 || !content)
	{
		free(content);
		return (NULL);
	}
	return (content);
}

char	*read_scene_file(char *path)
{
	int		fd;
	char	*content;

	if (!has_rt_extension(path))
	{
		parse_error("file must have .rt extension");
		return (NULL);
	}
	fd = open(path, O_RDONLY);
	if (fd < 0)
	{
		parse_error("cannot open scene file");
		return (NULL);
	}
	content = read_file(fd);
	close(fd);
	if (!content)
		parse_error("cannot read scene file");
	return (content);
}
