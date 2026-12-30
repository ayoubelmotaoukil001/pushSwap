# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ael-mota <ael-mota@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/21 02:32:00 by ael-mota          #+#    #+#              #
#    Updated: 2026/12/26 03:45:30 by ael-mota         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= push_swap
BONUS		= checker
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -Iincludes -Ilibft
RM			= rm -f
LIBFT		= libft/libft.a

SRCS		= srcs/main.c \
			  srcs/parse.c \
			  srcs/parsing_utils.c \
			  srcs/push_swap_utils.c \
			  srcs/stack_init.c \
			  srcs/disorder.c \
			  srcs/ops_swap.c \
			  srcs/ops_push.c \
			  srcs/ops_rotate.c \
			  srcs/ops_rev_rotate.c \
			  srcs/algo_simple.c \
			  srcs/algo_medium.c \
			  srcs/algo_medium_utils.c \
			  srcs/algo_complex.c \
			  srcs/algo_adaptive.c

BONUS_SRCS	= srcs/parse.c \
			  srcs/parsing_utils.c \
			  srcs/push_swap_utils.c \
			  srcs/stack_init.c \
			  srcs/ops_swap.c \
			  srcs/ops_push.c \
			  srcs/ops_rotate.c \
			  srcs/ops_rev_rotate.c \
			  srcs/checker_bonus.c \
			  srcs/checker_exec_bonus.c

OBJS		= $(SRCS:.c=.o)
BONUS_OBJS	= $(BONUS_SRCS:.c=.o)

all: $(NAME)

$(LIBFT):
	$(MAKE) -C libft

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

bonus: $(BONUS)

$(BONUS): $(LIBFT) $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) $(LIBFT) -o $(BONUS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS) $(BONUS_OBJS)
	$(MAKE) -C libft clean

fclean: clean
	$(RM) $(NAME) $(BONUS)
	$(MAKE) -C libft fclean

re: fclean all

.PHONY: all bonus clean fclean re
