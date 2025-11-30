# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: fadzejli <fadzejli@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/11/06 10:47:21 by fadzejli          #+#    #+#              #
#    Updated: 2025/11/06 12:32:48 by fadzejli         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = fdf
CC = cc -Wall -Wextra -Werror -g
FLAGS = -Lmlx -lmlx -lXext -lX11 -lm
SRCS = gnl/get_next_line.c gnl/get_next_line_utils.c srcs/zoom.c \
	srcs/main.c srcs/init.c srcs/utils.c srcs/print.c srcs/keys.c \
	srcs/errors.c
OBJS = $(SRCS:.c=.o)
INC = fdf.h
LIBFT = libft/libft.a
PRINTF = printf/libftprintf.a

all : $(NAME)

%.o : %.c
	$(CC) -I. -c $< -o $@

$(NAME) : $(OBJS) $(INC)
	make -C printf
	make -C libft
	$(CC) $(OBJS) ${PRINTF} ${LIBFT} $(FLAGS) -o $@

clean :
	rm -rf $(OBJS)
	make clean -C printf
	make clean -C libft

fclean: clean
	rm -rf $(NAME)
	rm -rf ${PRINTF}
	rm -rf ${LIBFT}

re: fclean all

.PHONY : all clean fclean re
