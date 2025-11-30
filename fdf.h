/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fadzejli <fadzejli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 10:47:30 by fadzejli          #+#    #+#             */
/*   Updated: 2025/11/07 19:18:09 by fadzejli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FDF_H
# define FDF_H

# include "libft/libft.h"
# include "printf/ft_printf.h"
# include "gnl/get_next_line.h"
# include "mlx/mlx.h"
# include "mlx/mlx_int.h"
# include <stdlib.h>
# include <math.h>
# include <gmp.h>
# include <limits.h>
# include <float.h>
# include <stdio.h>

# define ESC_KEY 65307
# define ZOOM_IN 65451
# define ZOOM_OUT 65453

# define WIN_H 600
# define WIN_W 800

typedef struct s_pos_2D
{
	float	x;
	float	y;
	int		color;
}	t_pos_2D;

typedef struct s_pos_3D
{
	int	x;
	int	y;
	int	z;
	int	color;
}	t_pos_3D;

typedef struct s_map
{
	t_pos_3D	**map;
	t_pos_2D	**proj;
	void		*mlx;
	void		*win;
	void		*img;
	char		*addr;
	int			endian;
	int			bits_per_pixel;
	int			line_length;
	int			height;
	int			width;
	float		zoom;
	int			z_max;
	int			z_min;
	float		offset_x;
	float		offset_y;
}	t_map;

void		mess_error(char *str);
int			ft_len(char **temp);
void		free_split(char **str, char *line, t_map *fdf);
void		map_init(int fd, t_map *fdf);
void		fill_map(int fd, t_map *fdf);
t_pos_2D	convert_iso(t_pos_3D map, float z_zoom, t_map *fdf);
void		print_map(t_map *fdf);
void		draw_map(t_map *fdf);
void		draw_line(t_pos_2D a, t_pos_2D b, t_map *fdf);
void		color_value(int *color, int *z, char *str);
float		calc_zoom(t_map *fdf);
void		calc_centr(t_map *fdf);
int			key_funct(int key_code, t_map *fdf);
int			close_prog(t_map *fdf);
void		free_fdf(t_map *fdf);
void		free_proj(t_map *fdf);
void		put_pixel_img(t_map *fdf, int x, int y, int color);
void		init_image(t_map *fdf);

#endif
