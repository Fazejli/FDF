/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fadzejli <fadzejli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 10:48:06 by fadzejli          #+#    #+#             */
/*   Updated: 2025/11/07 17:15:02 by fadzejli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../fdf.h"

int	main(int ac, char **av)
{
	t_map	*fdf;
	int		fd;

	if (ac != 2 || !av[1])
		mess_error("Check your arguments");
	fd = open(av[1], O_RDONLY);
	if (fd < 0)
		mess_error("Permission denied or non existing file");
	fdf = malloc(sizeof(t_map));
	if (!fdf)
		mess_error("Malloc failed");
	ft_memset(fdf, 0, sizeof(t_map));
	map_init(fd, fdf);
	fill_map(fd, fdf);
	fdf->mlx = mlx_init();
	fdf->win = mlx_new_window(fdf->mlx, WIN_W, WIN_H, "FDF");
	print_map(fdf);
	mlx_key_hook(fdf->win, &key_funct, fdf);
	mlx_hook(fdf->win, 17, 0, close_prog, fdf);
	mlx_loop(fdf->mlx);
	free_fdf(fdf);
	close(fd);
	return (0);
}
