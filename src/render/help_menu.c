/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   help_menu.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 19:36:00 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/06 19:36:00 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void	put_menu_line(t_app *app, int y, char *text)
{
	mlx_string_put(app->mlx, app->win, 17, y + 1, 0x000000, text);
	mlx_string_put(app->mlx, app->win, 16, y, 0xFFFFFF, text);
}

static void	put_preview_step(t_app *app, int y)
{
	char	line[] = "Preview step: 00 pixels per preview block";

	line[14] = '0' + app->preview_step / 10;
	line[15] = '0' + app->preview_step % 10;
	put_menu_line(app, y, line);
}

static void	draw_help_menu(t_app *app)
{
	put_menu_line(app, 22, "miniRT controls (H to hide)");
	put_menu_line(app, 54, "Left drag: move selected object");
	put_menu_line(app, 76, "Middle drag: rotate camera (pan)");
	put_menu_line(app, 98, "Right drag: rotate a plane or cylinder");
	put_menu_line(app, 120, "Right drag on empty space: rotate camera");
	put_menu_line(app, 142, "- / =: decrease / increase preview step");
	put_menu_line(app, 164, "Arrow keys: move camera on screen plane");
	put_menu_line(app, 186, "Mouse wheel: move camera forward / backward");
	put_preview_step(app, 220);
	put_menu_line(app, 254, "ESC: quit");
}

void	present_scene(t_app *app)
{
	mlx_put_image_to_window(app->mlx, app->win, app->img.ptr, 0, 0);
	if (app->show_help)
		draw_help_menu(app);
	else
		put_menu_line(app, 22, "miniRT controls (H to show)");
}