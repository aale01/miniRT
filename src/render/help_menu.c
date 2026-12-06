/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   help_menu.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 19:36:00 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/06 20:53:06 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

#define MENU_TITLE			"miniRT controls (H to hide)"
#define MENU_HIDDEN_TITLE	"miniRT controls (H to show)"
#define MENU_ACTIVE_LIGHT	"Active: point light (L disables; C locked)"
#define MENU_ACTIVE_CAMERA	"Active: camera (C disables; L locked)"
#define MENU_INACTIVE		"Movement inactive (press C or L to activate)"
#define MENU_PREVIEW_STEP	"Preview step: 00 pixels per preview block"
#define MENU1				"Left click selects; drag moves object"
#define MENU2				"Middle drag: rotate camera (pan)"
#define MENU3				"Right drag: rotate a plane or cylinder"
#define MENU4				"Right drag on empty space: rotate camera"
#define MENU5				"- / =: preview step"
#define MENU6				"Arrows: move active target on screen plane"
#define MENU7				"Wheel: move active target forward / backward"
#define MENU8				"L: toggle light; C: toggle camera movement"
#define MENU9				", / .: decrease / increase cylinder height"
#define MENU10				"[ / ]: radius - / + (cylinder/sphere)"
#define MENU11				"ESC: quit"

// writes with a black background
static void	put_menu_line(t_app *app, int y, char *text)
{
	mlx_string_put(app->mlx, app->win, 17, y + 1, 0x000000, text);
	mlx_string_put(app->mlx, app->win, 16, y, 0xFFFFFF, text);
}

static void	put_preview_step(t_app *app, int y)
{
	char	line[42];

	ft_strlcpy(line, MENU_PREVIEW_STEP, sizeof(line));
	line[14] = '0' + app->preview_step / 10;
	line[15] = '0' + app->preview_step % 10;
	put_menu_line(app, y, line);
}

static void	put_move_target(t_app *app, int y)
{
	if (app->movement_target == MOVE_TARGET_LIGHT)
		put_menu_line(app, y, MENU_ACTIVE_LIGHT);
	else if (app->movement_target == MOVE_TARGET_CAMERA)
		put_menu_line(app, y, MENU_ACTIVE_CAMERA);
	else
		put_menu_line(app, y, MENU_INACTIVE);
}

static void	draw_help_menu(t_app *app)
{
	int	base;
	int	sp;
	int	i;

	base = 20;
	sp = 20;
	i = 1;
	put_menu_line(app, base, MENU_TITLE);
	base += 10;
	put_move_target(app, base + sp * i);
	put_preview_step(app, base + sp * ++i);
	show_selected_object(app, base + sp * ++i);
	base += 10;
	put_menu_line(app, base + sp * ++i, MENU1);
	put_menu_line(app, base + sp * ++i, MENU2);
	put_menu_line(app, base + sp * ++i, MENU3);
	put_menu_line(app, base + sp * ++i, MENU4);
	put_menu_line(app, base + sp * ++i, MENU5);
	put_menu_line(app, base + sp * ++i, MENU6);
	put_menu_line(app, base + sp * ++i, MENU7);
	put_menu_line(app, base + sp * ++i, MENU8);
	put_menu_line(app, base + sp * ++i, MENU9);
	put_menu_line(app, base + sp * ++i, MENU10);
	base += 10;
	put_menu_line(app, base + sp * ++i, MENU11);
}

void	present_scene(t_app *app)
{
	mlx_put_image_to_window(app->mlx, app->win, app->img.ptr, 0, 0);
	if (app->show_help)
		draw_help_menu(app);
	else
	{
		put_menu_line(app, 20, MENU_HIDDEN_TITLE);
		put_move_target(app, 50);
		put_preview_step(app, 70);
		show_selected_object(app, 90);
	}
}
