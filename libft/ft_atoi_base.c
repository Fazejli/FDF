/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi_base.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fadzejli <fadzejli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/07 14:53:25 by fadzejli          #+#    #+#             */
/*   Updated: 2025/11/07 16:51:48 by fadzejli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_atoi_base(char *str, int base)
{
	int	result;
	int	digit;
	int	i;

	i = 0;
	result = 0;
	if (!str)
		return (0);
	if (str[0] == '0' && (str[1] == 'x' || str[1] == 'X'))
		i = 2;
	while (str[i])
	{
		if (str[i] >= '0' && str[i] <= '9')
			digit = str[i] - '0';
		else if (str[i] >= 'a' && str[i] <= 'f')
			digit = 10 + (str[i] - 'a');
		else if (str[i] >= 'A' && str[i] <= 'F')
			digit = 10 + (str[i] - 'A');
		else
			break ;
		result = result * base + digit;
		i++;
	}
	return (result);
}
