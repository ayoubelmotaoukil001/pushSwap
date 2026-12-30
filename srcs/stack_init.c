/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoub <ayoub@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 08:12:49 by ael-mota          #+#    #+#             */
/*   Updated: 2026/12/30 16:40:00 by ayoub            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	ft_add_back(t_node **stack, t_node *new_node)
{
	t_node	*last;

	if (!new_node || !stack)
		return ;
	if (*stack == NULL)
	{
		new_node->prev = new_node;
		new_node->next = new_node;
		*stack = new_node;
		return ;
	}
	last = (*stack)->prev;
	last->next = new_node;
	new_node->prev = last;
	new_node->next = *stack;
	(*stack)->prev = new_node;
}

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

int	ft_is_sorted(t_node *stack)
{
	t_node	*curr;

	curr = stack;
	if (curr->next == curr)
	{
		return (1);
	}
	while (curr->next != stack)
	{
		if (curr->value > curr->next->value)
		{
			return (0);
		}
		curr = curr->next;
	}
	return (1);
}

void	rank_stack_idx(t_node *stack_a)
{
	t_node		*curr;
	t_node		*cmp;
	int			rank;

	if (!stack_a)
		return ;
	curr = stack_a;
	while (curr)
	{
		rank = 0;
		cmp = stack_a;
		while (cmp)
		{
			if (cmp->value < curr->value)
				rank ++;
			cmp = cmp->next;
			if (cmp == stack_a)
				cmp = NULL;
		}
		curr->index = rank;
		curr = curr->next;
		if (curr == stack_a)
			curr = NULL;
	}
}

int	stack_init(int argc, char **argv, t_node **stack_a, t_config *cfg)
{
	int		start_idx;
	
	start_idx = parse_flags(argc , argv, cfg);
	if (start_idx == -1)
		return (-1);
	if (parse_args(argc, argv, start_idx, stack_a) == -1)
	{
		ft_free_stack(stack_a);
		return (-1);
	}
	
	rank_stack_idx(*stack_a);
	return (0);
}
