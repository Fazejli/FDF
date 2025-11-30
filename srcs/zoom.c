/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   zoom.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fadzejli <fadzejli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 10:48:26 by fadzejli          #+#    #+#             */
/*   Updated: 2025/11/07 18:50:31 by fadzejli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fdf.h"

typedef struct s_lim
{
	float	max;
	float	min;
	int		data;
}	t_lim;

float	calc_zoom(t_map *fdf)
{
	float	z_zoom;
	float	height_iso;
	float	width_iso;
	float	zoom_x;
	float	zoom_y;

	height_iso = (fdf->width + fdf->height) * sinf(M_PI / 6.0f);
	width_iso = (fdf->width + fdf->height) * cosf(M_PI / 6.0f);
	zoom_x = (WIN_W - 2 * 40) / width_iso;
	zoom_y = (WIN_H - 2 * 40) / height_iso;
	fdf->zoom = zoom_x;
	if (fdf->zoom > zoom_y)
		fdf->zoom = zoom_y;
	if (fdf->z_max == fdf->z_min)
		z_zoom = 1.0f;
	else
		z_zoom = fabs(((WIN_H - 2 * 40) - (height_iso * fdf->zoom))
				/ (fdf->z_max - fdf->z_min));
	if (fdf->z_max < fdf->z_min)
		z_zoom = fdf->zoom * 0.5f;
	return (z_zoom);
}

int	define_limits(t_lim *x, t_lim *y)
{
	x->max = -FLT_MAX;
	y->max = -FLT_MAX;
	x->min = FLT_MAX;
	y->min = FLT_MAX;
	return (0);
}

void	calc_centr(t_map *fdf)
{
	int		y;
	int		x;
	t_lim	lim_x;
	t_lim	lim_y;

	y = define_limits(&lim_x, &lim_y);
	while (y < fdf->height)
	{
		x = 0;
		while (x < fdf->width)
		{
			if (fdf->proj[y][x].x < lim_x.min)
				lim_x.min = fdf->proj[y][x].x;
			if (fdf->proj[y][x].x > lim_x.max)
				lim_x.max = fdf->proj[y][x].x;
			if (fdf->proj[y][x].y < lim_y.min)
				lim_y.min = fdf->proj[y][x].y;
			if (fdf->proj[y][x].y > lim_y.max)
				lim_y.max = fdf->proj[y][x].y;
			x++;
		}
		y++;
	}
	fdf->offset_x = (WIN_W - (lim_x.max - lim_x.min)) / 2.0f - lim_x.min;
	fdf->offset_y = (WIN_H - (lim_y.max - lim_y.min)) / 2.0f - lim_y.min;
}
