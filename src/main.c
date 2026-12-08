/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 22:43:50 by abecucci          #+#    #+#             */
/*   Updated: 2026/11/24 16:50:56 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	main(int argc, char **argv)
{
	t_app	app;

	if (argc != 2)
		return (parse_error("usage: ./miniRT scene.rt"));
	ft_bzero(&app, sizeof(t_app));
	if (!parse_scene(argv[1], &app.scene))
		return (EXIT_FAILURE);
	if (!app_init(&app))
	{
		app_destroy(&app);
		return (EXIT_FAILURE);
	}
	camera_init(&app.scene.camera, app.width, app.height);
	render_scene(&app);
	setup_hooks(&app);
	mlx_loop(app.mlx);
	app_destroy(&app);
	return (EXIT_SUCCESS);
}
