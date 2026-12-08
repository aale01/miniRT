#include "minirt.h"

void on_close(void *param)
{
	t_app *app = param;
	mlx_close_window(app->mlx);
}

static void key_callback(mlx_key_data_t keydata, void *param)
{
	if (keydata.action == MLX_PRESS)
		on_key(keydata.key, param);
}

void setup_hooks(t_app *app)
{
	mlx_close_hook(app->mlx, on_close, app);
	mlx_key_hook(app->mlx, key_callback, app);
	setup_mouse_hooks(app);
}
