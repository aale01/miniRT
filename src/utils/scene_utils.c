/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scene_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 16:29:45 by abecucci          #+#    #+#             */
/*   Updated: 2026/10/22 18:43:03 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

t_object	*object_new(t_type type)
{
	t_object	*o;

	o = ft_calloc(1, sizeof(t_object));
	if (!o)
		return (NULL);
	o->type = type;
	return (o);
}

void	object_add(t_object **head, t_object *obj)
{
	t_object	*last;

	if (!*head)
	{
		*head = obj;
		return ;
	}
	last = *head;
	while (last->next)
		last = last->next;
	last->next = obj;
}

void	scene_free(t_scene *sc)
{
	t_object	*next;

	while (sc->objects)
	{
		next = sc->objects->next;
		free(sc->objects);
		sc->objects = next;
	}
}
