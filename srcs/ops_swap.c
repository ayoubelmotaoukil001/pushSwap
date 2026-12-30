/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_swap.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoub <ayoub@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 02:32:00 by ael-mota          #+#    #+#             */
/*   Updated: 2026/12/21 09:42:31 by ayoub            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	swap_ls(t_node **stack)
{
	t_node	*first;
	t_node	*sec;
	int		temp;
	int		ti;

	first = (*stack);
	sec = (*stack)->next;
	temp = first->value;
	first->value = sec->value;
	sec->value = temp;
	ti = first->index;
	first->index = sec->index;
	sec->index = ti;
}

void	sa(t_node **a, t_config *cfg)
{
	if (!a || !(*a) || (*a)->next == (*a))
		return ;
	swap_ls(a);
	write(1, "sa\n", 3);
	cfg->ops.sa++;
	cfg->ops.total++;
}

void	sb(t_node **b, t_config *cfg)
{
	if (!b || !(*b) || (*b)->next == (*b))
		return ;
	swap_ls(b);
	write(1, "sb\n", 3);
	cfg->ops.sb++;
	cfg->ops.total++;
}

void	ss(t_node **a, t_node **b, t_config *cfg)
{
	int	swapped;

	swapped = 0;
	if (a != NULL && *a != NULL && (*a)->next != *a)
	{
		swap_ls(a);
		swapped = 1;
	}
	if (b != NULL && *b != NULL && (*b)->next != *b)
	{
		swap_ls(b);
		swapped = 1;
	}
	if (swapped == 1)
	{
		write(1, "ss\n", 3);
		cfg->ops.ss++;
		cfg->ops.total++;
	}
}
