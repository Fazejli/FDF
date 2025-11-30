/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fadzejli <fadzejli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 10:47:52 by fadzejli          #+#    #+#             */
/*   Updated: 2025/11/08 16:24:36 by fadzejli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fdf.h"

void	update_z(t_map *fdf, int z)
{
	if (z < fdf->z_min)
		fdf->z_min = z;
	if (z > fdf->z_max)
		fdf->z_max = z;
}

void	malloc_map(t_map *fdf)
{
	int			y;
	t_pos_3D	*big_block;

	y = 0;
	fdf->map = malloc(sizeof(t_pos_3D *) * fdf->height);
	if (!fdf->map)
		mess_error("Malloc failed");
	big_block = malloc(sizeof(t_pos_3D) * fdf->height * fdf->width);
	if (!big_block)
		mess_error("Malloc failed");
	while (y < fdf->height)
	{
		fdf->map[y] = big_block + (y * fdf->width);
		y++;
	}
}

static void	init_values(t_map *fdf)
{
	fdf->height = 0;
	fdf->width = -1;
	fdf->z_min = INT_MAX;
	fdf->z_max = INT_MIN;
}

void	map_init(int fd, t_map *fdf)
{
	char	*line;
	int		verif;
	char	**temp;

	init_values(fdf);
	line = get_next_line(fd);
	while (line)
	{
		temp = ft_split(line, ' ');
		verif = ft_len(temp);
		if (fdf->width == -1)
			fdf->width = verif;
		else if (verif != fdf->width)
		{
			free_split(temp, line, fdf);
			close(fd);
			get_next_line(-1);
			mess_error("Invalid map");
		}
		fdf->height++;
		free_split(temp, line, 0);
		line = get_next_line(fd);
	}
	lseek(fd, 0, SEEK_SET);
	malloc_map(fdf);
}

void	fill_map(int fd, t_map *fdf)
{
	int		y;
	int		x;
	char	*line;
	char	**temp;

	y = 0;
	while (y < fdf->height)
	{
		line = get_next_line(fd);
		temp = ft_split(line, ' ');
		if (!line || !temp)
			mess_error("Split failed");
		x = 0;
		while (x < fdf->width)
		{
			fdf->map[y][x].x = x;
			fdf->map[y][x].y = y;
			color_value(&fdf->map[y][x].color, &fdf->map[y][x].z, temp[x]);
			update_z(fdf, fdf->map[y][x].z);
			x++;
		}
		free_split(temp, line, 0);
		y++;
	}
	close(fd);
}
