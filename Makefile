# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ael-mota <ael-mota@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/21 02:32:00 by ael-mota          #+#    #+#              #
#    Updated: 2026/12/21 02:32:00 by ael-mota         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME		= push_swap
BONUS		= checker
CC			= cc
CFLAGS		= -Wall -Wextra -Werror -Iincludes -Ilibft
RM			= rm -f

LIBFT_DIR	= libft
LIBFT		= $(LIBFT_DIR)/libft.a

SRCS		= srcs/parse.c \
			  srcs/stack_init.c \
			  srcs/ops_swap.c \
			  srcs/ops_push.c \
			  srcs/ops_rotate.c \
			  srcs/ops_rev_rotate.c
#SRCS		+= srcs/main.c
#SRCS		+= srcs/disorder.c
#SRCS		+= srcs/algo_simple.c
#SRCS		+= srcs/algo_medium.c
#SRCS		+= srcs/algo_complex.c
#SRCS		+= srcs/algo_adaptive.c

BONUS_SRCS	= srcs/parse.c \
			  srcs/stack_init.c
#BONUS_SRCS	+= srcs/ops_swap.c
#BONUS_SRCS	+= srcs/ops_push.c
#BONUS_SRCS	+= srcs/ops_rotate.c
#BONUS_SRCS	+= srcs/ops_rev_rotate.c
#BONUS_SRCS	+= srcs/checker_bonus.c
#BONUS_SRCS	+= srcs/checker_exec_bonus.c

OBJS		= $(SRCS:.c=.o)
BONUS_OBJS	= $(BONUS_SRCS:.c=.o)

all: $(NAME)

$(LIBFT):
	@if [ -f $(LIBFT_DIR)/Makefile ]; then $(MAKE) -C $(LIBFT_DIR); fi

$(NAME): $(LIBFT) $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(LIBFT) -o $(NAME)

bonus: $(BONUS)

$(BONUS): $(LIBFT) $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) $(LIBFT) -o $(BONUS)

srcs/%_bonus.o: srcs/%_bonus.c includes/push_swap_bonus.h includes/push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

srcs/%.o: srcs/%.c includes/push_swap.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS) $(BONUS_OBJS)
	@if [ -f $(LIBFT_DIR)/Makefile ]; then $(MAKE) -C $(LIBFT_DIR) clean; fi

fclean: clean
	$(RM) $(NAME) $(BONUS)
	@if [ -f $(LIBFT_DIR)/Makefile ]; then $(MAKE) -C $(LIBFT_DIR) fclean; fi

re: fclean all

.PHONY: all bonus clean fclean re
