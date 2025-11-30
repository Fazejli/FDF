# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: fadzejli <fadzejli@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/04/22 14:41:02 by fadzejli          #+#    #+#              #
#    Updated: 2025/11/06 12:29:56 by fadzejli         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = libft.a
CC = cc -Wall -Wextra -Werror -g
SRCS = ft_strlen.c \
	ft_putchar_fd.c \
	ft_putstr_fd.c \
	ft_split.c \
	ft_atoi.c \
	ft_atoi_base.c \
	ft_bzero.c \
	ft_memset.c
OBJS = $(SRCS:.c=.o)
INC = libft.h

all : $(NAME)

%.o : %.c $(INC)
	$(CC) -I. -c $< -o $@

$(NAME): $(OBJS) $(INC)
	ar rcs $(NAME) $(OBJS)

clean :
	rm -rf $(OBJS)

fclean : clean
	rm -rf $(NAME)

re : clean fclean all

.PHONY: clean fclean re
