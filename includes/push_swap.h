/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoub <ayoub@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 06:56:28 by ael-mota          #+#    #+#             */
/*   Updated: 2026/12/30 15:59:12 by ayoub            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "libft.h"
# include <limits.h>

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

typedef enum e_strategy
{
	START_NONE,
	START_SIMPLE,
	START_MEDIUM,
	START_COMPLEX,
	START_ADAPTIVE
}	t_strategy;

typedef struct s_ops
{
	int		ra;
	int		rb;
	int		rr;
	int		sa;
	int		sb;
	int		ss;
	int		pa;
	int		pb;
	int		rra;
	int		rrb;
	int		rrr;
	int		total;
}	t_ops;

typedef struct s_config
{
	t_strategy	strategy;
	int			bench;
	t_ops		ops;
}	t_config;

/* stack */
t_node	*ft_add_node(int value);
void	ft_add_back(t_node **stack, t_node *new_node);
void	ft_free_stack(t_node **stack);
int		ft_lssize(t_node *stack);
int		ft_is_sorted(t_node *stack);
int		stack_init(int argc, char **argv, t_node **stack_a, t_config *cfg);

/* parsing */
int		parse_flags(int argc, char **argv, t_config *cfg);
int		parse_args(int argc, char **argv, int start, t_node **stack_a);
int		process_tokens(char **tokens, t_node **start_a);
int		append_tokens(t_node **start, int value);
void	free_tokens(char **tokens);
int		is_valid_syntax(char *str_num);
int		set_strategy(char **argv, t_config *cfg);
int		has_duplicate(t_node *stack_a, int nb);
long	ft_atol(const char *str_num);
int		ft_strcmp(const char *s1, const char *s2);

/* ops */
void	ra(t_node **a);
void	rb(t_node **b);
void	rr(t_node **a, t_node **b);
void	rra(t_node **a);
void	rrb(t_node **b);
void	rrr(t_node **a, t_node **b);
void	sa(t_node **a);
void	sb(t_node **b);
void	ss(t_node **a, t_node **b);
void	pa(t_node **a, t_node **b);
void	pb(t_node **a, t_node **b);

/* algos */
t_node	*find_min(t_node *stack);
t_node	*find_max(t_node *stack);
int		get_pos(t_node *stack, int target);
void	simple(t_node **a, t_node **b);
void	index_stack(t_node *stack);
int		ft_sqrt(int size);
int		get_chunk_size(t_node *stack);
void	push_chunks_to_b(t_node **a, t_node **b, int chunk_size);
void	push_back_to_a(t_node **a, t_node **b);
void	medium(t_node **a, t_node **b);
void	sort_three(t_node **a);
void	sort_five(t_node **a, t_node **b);
int		get_size_of_number(int n);
void	complex(t_node **a, t_node **b);
double	compute_disorder(t_node *a);
void	adaptive(t_node **a, t_node **b);

#endif
