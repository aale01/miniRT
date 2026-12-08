/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   defines.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 17:09:54 by abecucci          #+#    #+#             */
/*   Updated: 2026/12/07 20:37:38 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef DEFINES_H
# define DEFINES_H

# define SUCCESS		0
# define FAILURE		1
# define EXIT_SUCCESS	0
# define EXIT_FAILURE	1

# define EPSILON	1e-6

# define WIDTH	800
# define HEIGHT	600

# define KEY_ESC				65307
# define KEY_HELP				104
# define KEY_MOVE_CAMERA		99
# define KEY_MOVE_LIGHT			108
# define KEY_LEFT				65361
# define KEY_UP					65362
# define KEY_RIGHT				65363
# define KEY_DOWN				65364
# define KEY_PREVIEW_STEP_DOWN	45
# define KEY_PREVIEW_STEP_UP	61
# define KEY_RADIUS_DOWN		91
# define KEY_RADIUS_UP			93
# define KEY_HEIGHT_DOWN		44
# define KEY_HEIGHT_UP			46

# define ROTATION_SPEED		0.01
# define CAMERA_MOVE_STEP	1.0
# define OBJECT_SIZE_STEP	0.1
# define OBJECT_SIZE_MIN	0.1

# define PREVIEW_STEP_DEFAULT	8
# define PREVIEW_STEP_MIN		1
# define PREVIEW_STEP_MAX		64

#endif //DEFINES_H
