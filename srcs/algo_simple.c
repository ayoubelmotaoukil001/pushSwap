/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_simple.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoub <ayoub@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 02:32:00 by ael-mota          #+#    #+#             */
/*   Updated: 2026/12/25 01:04:51 by ayoub            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_lssize(t_node *stack)
{
	int		count;
	t_node	*curr;

	count = 0;
	curr = stack->next;
	count++;
	if (curr->next == curr)
	{
		count = 1;
		return (count);
	}
	while (curr->next != stack)
	{
		count++;
		curr = curr->next;
	}
	count++;
	return (count);
}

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

static void	rotate_to_top(t_node **a, int pos, int size)
{
	if (pos > size / 2)
	{
		while (pos < size)
		{
			rra(a);
			pos++;
		}
	}
	else
	{
		while (pos > 0)
		{
			ra(a);
			pos--;
		}
	}
}

void	simple(t_node **a, t_node **b)
{
	int		size;
	t_node	*min;
	int		pos;

	while (*a != NULL)
	{
		size = ft_lssize(*a);
		min = find_min(*a);
		pos = get_pos(*a, min->value);
		rotate_to_top(a, pos, size);
		pb(a, b);
	}
	while (*b != NULL)
		pa(a, b);
}
