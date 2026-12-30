/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoub <ayoub@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 02:32:00 by ael-mota          #+#    #+#             */
/*   Updated: 2026/12/30 02:04:15 by ayoub            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	index_stack(t_node *stack)
{
	t_node	*curr;
	t_node	*cmp;
	int		i;
	int		j;

	if (!stack)
		return ;
	curr = stack;
	i = 0;
	while (i < ft_lssize(stack))
	{
		curr->index = 0;
		cmp = stack;
		j = 0;
		while (j < ft_lssize(stack))
		{
			if (curr->value > cmp->value)
				curr->index++;
			cmp = cmp->next;
			j++;
		}
		curr = curr->next;
		i++;
	}
}

void	push_chunks_to_b(t_node **a, t_node **b, int chunk_size)
{
	int	size;
	int	i;

	size = ft_lssize(*a);
	i = 0;
	while (i < size)
	{
		if ((*a)->index <= i)
		{
			pb(a, b);
			rb(b);
			i++;
		}
		else if ((*a)->index <= chunk_size + i)
		{
			pb(a, b);
			i++;
		}
		else
			ra(a);
	}
}

void	push_back_to_a(t_node **a, t_node **b)
{
	int		size;
	int		pos;
	t_node	*max;

	while (*b != NULL)
	{
		size = ft_lssize(*b);
		max = find_max(*b);
		pos = get_pos(*b, max->value);
		if (pos > size / 2)
		{
			while (pos++ < size)
				rrb(b);
		}
		else
		{
			while (pos-- > 0)
				rb(b);
		}
		pa(a, b);
	}
}

void	medium(t_node **a, t_node **b)
{
	int	chunk_s;
	int	size;

	if (!a || !b || !*a || ft_is_sorted(*a))
		return ;
	size = ft_lssize(*a);
	if (size == 2)
		sa(a);
	else if (size == 3)
		sort_three(a);
	else if (size <= 5)
		sort_five(a, b);
	else
	{
		index_stack(*a);
		chunk_s = get_chunk_size(*a);
		push_chunks_to_b(a, b, chunk_s);
		push_back_to_a(a, b);
	}
}
