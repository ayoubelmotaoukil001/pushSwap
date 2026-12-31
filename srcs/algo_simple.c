/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoub <ayoub@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 02:32:00 by ael-mota          #+#    #+#             */
/*   Updated: 2026/12/31 15:32:06 by ayoub            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_node	*find_min(t_node *stack)
{
	t_node	*curr;
	t_node	*min;

	curr = stack->next;
	min = stack;
	while (curr != stack)
	{
		if (curr->value < min->value)
		{
			min = curr;
		}
		curr = curr->next;
	}
	return (min);
}

int	get_pos(t_node *stack, int target)
{
	t_node	*curr;
	int		pos;

	curr = stack;
	pos = 0;
	while (curr->next != stack)
	{
		if (curr->value == target)
		{
			return (pos);
		}
		curr = curr->next;
		pos++;
	}
	if (curr->value == target)
	{
		return (pos);
	}
	return (-1);
}

static void	rotate_to_top(t_node **a, int pos, int size, t_config *cfg)
{
	if (pos > size / 2)
	{
		while (pos < size)
		{
			rra(a, cfg);
			pos++;
		}
	}
	else
	{
		while (pos > 0)
		{
			ra(a, cfg);
			pos--;
		}
	}
}

static void	selection_sort(t_node **a, t_node **b, t_config *cfg)
{
	int		size;
	t_node	*min;
	int		pos;

	while (*a != NULL && ft_is_sorted(*a) == 0)
	{
		size = ft_lssize(*a);
		min = find_min(*a);
		pos = get_pos(*a, min->value);
		rotate_to_top(a, pos, size, cfg);
		if (!ft_is_sorted(*a))
		{
			pb(a, b, cfg);
		}
	}
	while (*b != NULL)
		pa(a, b, cfg);
}

void	simple(t_node **a, t_node **b, t_config *cfg)
{
	int	size;

	if (!a || !b || !*a || ft_is_sorted(*a))
		return ;
	size = ft_lssize(*a);
	if (size == 2)
		sa(a, cfg);
	else if (size == 3)
		sort_three(a, cfg);
	else if (size <= 5)
		sort_five(a, b, cfg);
	else
		selection_sort(a, b, cfg);
}
