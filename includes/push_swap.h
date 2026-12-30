/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoub <ayoub@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 06:56:28 by ael-mota          #+#    #+#             */
/*   Updated: 2026/12/26 03:47:57 by ayoub            ###   ########.fr       */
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

t_node	*ft_add_node(int value);
void	ft_add_back(t_node **stack, t_node *new_node);
void	ft_free_stack(t_node **stack);
int		ft_lssize(t_node *stack);
int		ft_is_sorted(t_node *stack);

int		ft_is_valid_number(const char *str);
long	ft_atol(const char *str);
void	ft_free_split(char **split);
int		ft_check_duplicates(t_node *stack, int num);
int		ft_parse_args(int argc, char **argv, t_node **a);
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
void	radix_sort(t_node **a, t_node **b);

#endif
