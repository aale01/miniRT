/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_numbers.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abecucci <abecucci@student.42roma.it>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/21 16:28:13 by abecucci          #+#    #+#             */
/*   Updated: 2026/10/22 18:15:03 by abecucci         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

static int	parse_int_part(char **s, double *out)
{
	int	digits;

	digits = 0;
	*out = 0.0;
	while (ft_isdigit(**s))
	{
		*out = *out * 10.0 + (**s - '0');
		(*s)++;
		digits++;
	}
	return (digits);
}

static int	parse_frac_part(char **s, double *out)
{
	double	scale;
	int		digits;

	digits = 0;
	scale = 0.1;
	while (ft_isdigit(**s))
	{
		*out += (**s - '0') * scale;
		scale /= 10.0;
		(*s)++;
		digits++;
	}
	return (digits);
}

int	parse_double(char *s, double *out)
{
	double	sign;
	int		digits;

	sign = 1.0;
	if (*s == '-' || *s == '+')
	{
		if (*s == '-')
			sign = -1.0;
		s++;
	}
	digits = parse_int_part(&s, out);
	if (*s == '.')
	{
		s++;
		digits += parse_frac_part(&s, out);
	}
	if (digits == 0 || *s != '\0')
		return (0);
	*out *= sign;
	return (1);
}

int	parse_vec3(char *s, t_vec3 *out)
{
	char	**parts;
	int		ok;

	if (count_char(s, ',') != 2)
		return (0);
	parts = ft_split(s, ',');
	if (!parts)
		return (0);
	ok = count_tokens(parts) == 3
		&& parse_double(parts[0], &out->x)
		&& parse_double(parts[1], &out->y)
		&& parse_double(parts[2], &out->z);
	free_tokens(parts);
	return (ok);
}
