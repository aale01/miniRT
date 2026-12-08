/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   defines.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 17:09:54 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/08 20:14:02 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DEFINES_H
# define DEFINES_H

// # include "MLX42/MLX42.h"

# define SUCCESS		0
# define FAILURE		1
# define EXIT_SUCCESS	0
# define EXIT_FAILURE	1

# define EPSILON	1e-6

# define WINDOW_WIDTH_DEFAULT	800
# define WINDOW_HEIGHT_DEFAULT	600

# define KEY_HELP				MLX_KEY_H
# define KEY_MOVE_CAMERA		MLX_KEY_C
# define KEY_MOVE_LIGHT			MLX_KEY_L
# define KEY_PREVIEW_STEP_DOWN	MLX_KEY_MINUS
# define KEY_PREVIEW_STEP_UP	MLX_KEY_EQUAL
# define KEY_RADIUS_DOWN		MLX_KEY_LEFT_BRACKET
# define KEY_RADIUS_UP			MLX_KEY_RIGHT_BRACKET
# define KEY_HEIGHT_DOWN		MLX_KEY_COMMA
# define KEY_HEIGHT_UP			MLX_KEY_PERIOD


# define ROTATION_SPEED		0.01
# define CAMERA_MOVE_STEP	1.0
# define OBJECT_SIZE_STEP	0.1
# define OBJECT_SIZE_MIN	0.1

# define PREVIEW_STEP_DEFAULT	8
# define PREVIEW_STEP_MIN		1
# define PREVIEW_STEP_MAX		64

#endif //DEFINES_H
