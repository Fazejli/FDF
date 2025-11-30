/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fadzejli <fadzejli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 10:48:17 by fadzejli          #+#    #+#             */
/*   Updated: 2025/11/07 19:14:56 by fadzejli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fdf.h"

void	free_proj(t_map *fdf)
{
	if (!fdf || !fdf->proj)
		return ;
	free(fdf->proj[0]);
	free(fdf->proj);
	fdf->proj = NULL;
}

int	ft_len(char **temp)
{
	int	i;

	i = 0;
	if (!**temp)
		return (0);
	while (temp[i] && *temp[i])
		i++;
	return (i);
}

void	color_value(int *color, int *z, char *str)
{
	char	**temp;

	*color = 0xFFFFFF;
	temp = ft_split(str, ',');
	if (!temp)
		mess_error("Split fail");
	*z = ft_atoi(temp[0]);
	if (temp[1])
		*color = ft_atoi_base(temp[1], 16);
	if ((*z >= -1 && *z <= 1) && *z != 0 && *color == 0xFFFFFF)
		*color = 0x800080;
	free_split(temp, NULL, NULL);
}

t_pos_2D	convert_iso(t_pos_3D map, float z_zoom, t_map *fdf)
{
	t_pos_2D	proj;

	proj.x = (map.x - map.y) * cos(M_PI / 6.0f) * fdf->zoom;
	proj.y = (map.x + map.y) * sin(M_PI / 6.0f)
		* fdf->zoom - (map.z / 2.0f * z_zoom);
	proj.color = map.color;
	return (proj);
}

/* put_pixel_img : écrit une couleur dans le buffer (avec clipping) */
void	put_pixel_img(t_map *fdf, int x, int y, int color)
{
	int		bpp;
	int		line;
	char	*dst;

	if (x < 0 || x >= WIN_W || y < 0 || y >= WIN_H)
		return ;
	bpp = fdf->bits_per_pixel / 8;
	line = y * fdf->line_length + x * bpp;
	dst = fdf->addr + line;
	*(unsigned int *)dst = (unsigned int)color;
}
