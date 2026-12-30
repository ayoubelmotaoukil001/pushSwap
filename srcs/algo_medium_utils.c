/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_medium_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoub <ayoub@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/26 03:32:00 by ael-mota          #+#    #+#             */
/*   Updated: 2026/12/26 03:47:03 by ayoub            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_sqrt(int size)
{
	int	i;

	i = 1;
	if (size <= 0)
		return (0);
	while (i < size / i)
		i++;
	return (i);
}

int	get_chunk_size(t_node *stack)
{
	int	size;
	int	chunk_size;

	size = ft_lssize(stack);
	chunk_size = ft_sqrt(size);
	return (chunk_size * 1.5);
}

t_node	*find_max(t_node *stack)
{
	t_node	*curr;
	t_node	*max;

	if (!stack)
		return (NULL);
	curr = stack->next;
	max = stack;
	while (curr != stack)
	{
		if (curr->index > max->index)
			max = curr;
		curr = curr->next;
	}
	return (max);
}

void	sort_three(t_node **a, t_config *cfg)
{
	int	first;
	int	second;
	int	third;

	first = (*a)->value;
	second = (*a)->next->value;
	third = (*a)->next->next->value;
	if (first > second && first > third)
		ra(a, cfg);
	else if (second > first && second > third)
		rra(a, cfg);
	if ((*a)->value > (*a)->next->value)
		sa(a, cfg);
}

void	sort_five(t_node **a, t_node **b, t_config *cfg)
{
	int		size;
	int		pos;
	t_node	*min;

	while (ft_lssize(*a) > 3)
	{
		size = ft_lssize(*a);
		min = find_min(*a);
		pos = get_pos(*a, min->value);
		if (pos > size / 2)
		{
			while (pos++ < size)
				rra(a, cfg);
		}
		else
		{
			while (pos-- > 0)
				ra(a, cfg);
		}
		pb(a, b, cfg);
	}
	sort_three(a, cfg);
	while (*b != NULL)
		pa(a, b, cfg);
}
