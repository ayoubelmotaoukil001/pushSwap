# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ayoub <ayoub@student.42.fr>                +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/21 02:32:00 by ael-mota          #+#    #+#              #
#    Updated: 2027/01/01 02:12:52 by ayoub            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= push_swap
BONUS		= checker
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -Iincludes
RM			= rm -f

SRCS		= srcs/main.c \
			  srcs/parse.c \
			  srcs/parsing_utils.c \
			  srcs/push_swap_utils.c \
			  srcs/ft_split.c \
			  srcs/stack_init.c \
			  srcs/ops_swap.c \
			  srcs/ops_push.c \
			  srcs/ops_rotate.c \
			  srcs/ops_rev_rotate.c \
			  srcs/algo_simple.c \
			  srcs/algo_medium.c \
			  srcs/algo_medium_utils.c \
			  srcs/algo_complex.c \
			  srcs/algo_adaptive.c \
			  srcs/print_bench.c

BONUS_SRCS	= srcs/parse.c \
			  srcs/parsing_utils.c \
			  srcs/push_swap_utils.c \
			  srcs/ft_split.c \
			  srcs/stack_init.c \
			  srcs/checker_bonus.c \
			  srcs/checker_exec_bonus.c

OBJS		= $(SRCS:.c=.o)
BONUS_OBJS	= $(BONUS_SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

bonus: $(BONUS)

$(BONUS): $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) -o $(BONUS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJS): includes/push_swap.h
srcs/checker_bonus.o srcs/checker_exec_bonus.o: includes/push_swap.h includes/push_swap_bonus.h

clean:
	$(RM) $(OBJS) $(BONUS_OBJS)

fclean: clean
	$(RM) $(NAME) $(BONUS)

re: fclean all

.PHONY: all bonus clean fclean re
