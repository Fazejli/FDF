/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keys.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fadzejli <fadzejli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 10:47:56 by fadzejli          #+#    #+#             */
/*   Updated: 2025/11/07 17:10:53 by fadzejli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fdf.h"

void	free_fdf(t_map *fdf)
{
	int		y;

	y = 0;
	if (!fdf)
		return ;
	if (fdf->map)
	{
		free(fdf->map[0]);
		free(fdf->map);
		fdf->map = NULL;
	}
	if (fdf->proj)
	{
		free(fdf->proj[0]);
		free(fdf->proj);
		fdf->proj = NULL;
	}
	if (fdf->win)
		mlx_destroy_window(fdf->mlx, fdf->win);
	if (fdf->img)
		mlx_destroy_image(fdf->mlx, fdf->img);
	if (fdf->mlx)
		mlx_destroy_display(fdf->mlx);
	free(fdf->mlx);
	free(fdf);
}

int	close_prog(t_map *fdf)
{
	if (fdf)
		free_fdf(fdf);
	exit(0);
	return (0);
}

int	key_funct(int key_code, t_map *fdf)
{
	if (!fdf)
		return (0);
	if (key_code == ESC_KEY)
		close_prog(fdf);
	else if (key_code == ZOOM_IN)
	{
		fdf->zoom *= 1.1f;
		mlx_destroy_image(fdf->mlx, fdf->img);
		print_map(fdf);
	}
	else if (key_code == ZOOM_OUT)
	{
		fdf->zoom *= 0.9f;
		print_map(fdf);
	}	
	return (0);
}
