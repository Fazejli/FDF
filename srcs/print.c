/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fadzejli <fadzejli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 10:48:11 by fadzejli          #+#    #+#             */
/*   Updated: 2025/11/07 18:51:23 by fadzejli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fdf.h"

void	malloc_proj(t_map *fdf)
{
	int			y;
	t_pos_2D	*big_block;

	y = 0;
	fdf->proj = malloc(sizeof(t_pos_2D *) * fdf->height);
	if (!fdf->proj)
		mess_error("Malloc failed");
	big_block = malloc(sizeof(t_pos_2D) * fdf->height * fdf->width);
	if (!big_block)
		mess_error("Malloc failed");
	while (y < fdf->height)
	{
		fdf->proj[y] = big_block + (y * fdf->width);
		y++;
	}
}

void	draw_line(t_pos_2D point1, t_pos_2D point2, t_map *fdf)
{
	int		steps;
	float	x_med;
	float	y_med;

	if (fabs(point2.x - point1.x) > fabs(point2.y - point1.y))
		steps = (int)fabs(point2.x - point1.x);
	else
		steps = (int)fabs(point2.y - point1.y);
	if (steps == 0)
	{
		put_pixel_img(fdf, (int)point1.x + fdf->offset_x,
			(int)point1.y + fdf->offset_y, (int)point1.color);
		return ;
	}
	x_med = (point2.x - point1.x) / (float)steps;
	y_med = (point2.y - point1.y) / (float)steps;
	while (steps >= 0)
	{
		put_pixel_img(fdf, (int)point1.x + fdf->offset_x,
			(int)point1.y + fdf->offset_y, (int)point1.color);
		point1.x += x_med;
		point1.y += y_med;
		steps--;
	}
}

void	draw_map(t_map *fdf)
{
	int	x;
	int	y;

	y = 0;
	mlx_clear_window(fdf->mlx, fdf->win);
	while (y < fdf->height)
	{
		x = 0;
		while (x < fdf->width)
		{
			if (x < fdf->width - 1)
				draw_line(fdf->proj[y][x], fdf->proj[y][x + 1], fdf);
			if (y < fdf->height - 1)
				draw_line(fdf->proj[y][x], fdf->proj[y + 1][x], fdf);
			x++;
		}
		y++;
	}
}

/* init_image : crée l'image et stocke l'addr */
void	init_image(t_map *fdf)
{
	if (fdf && fdf->img)
		mlx_destroy_image(fdf->mlx, fdf->img);
	fdf->img = mlx_new_image(fdf->mlx, WIN_W, WIN_H);
	fdf->addr = mlx_get_data_addr(fdf->img, &fdf->bits_per_pixel,
			&fdf->line_length, &fdf->endian);
}

void	print_map(t_map *fdf)
{
	int		y;
	int		x;
	float	z_zoom;

	y = 0;
	if (fdf->proj)
		free_proj(fdf);
	z_zoom = calc_zoom(fdf);
	malloc_proj(fdf);
	if (!fdf->proj)
		mess_error("Malloc fail");
	while (y < fdf->height)
	{
		x = 0;
		while (x < fdf->width)
		{
			fdf->proj[y][x] = convert_iso(fdf->map[y][x], z_zoom, fdf);
			x++;
		}
		y++;
	}
	calc_centr(fdf);
	init_image(fdf);
	draw_map(fdf);
	mlx_put_image_to_window(fdf->mlx, fdf->win, fdf->img, 0, 0);
}
