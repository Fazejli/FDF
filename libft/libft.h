/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   libft.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fadzejli <fadzejli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/22 14:40:55 by fadzejli          #+#    #+#             */
/*   Updated: 2025/11/07 16:52:04 by fadzejli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LIBFT_H
# define LIBFT_H

# include <strings.h>
# include <unistd.h>
# include <stdlib.h>

void	ft_putchar_fd(char c, int fd);
void	ft_putstr_fd(char *s, int fd);
int		ft_strlen(char *s);
char	**ft_split(char *str, char c);
int		ft_atoi(char *str);
int		ft_atoi_base(char *str, int base);
void	ft_bzero(void *s, int n);
void	*ft_memset(void *s, int c, size_t n);

#endif
