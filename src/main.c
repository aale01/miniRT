/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/20 22:43:50 by abecucci          #+#    #+#             */
/*   Updated: 2026/10/22 17:22:49 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void	fill_test(t_app *app)
{
	int	x;
	int	y;

	y = 0;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			put_pixel(&app->img, x, y, color_to_int(vec_new(
						(double)x / WIDTH, (double)y / HEIGHT, 0.2)));
			x++;
		}
		y++;
	}
}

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
	fill_test(&app);
	setup_hooks(&app);
	mlx_loop(app.mlx);
	app_destroy(&app);
	return (EXIT_SUCCESS);
}
