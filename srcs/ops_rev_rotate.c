/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_rev_rotate.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoub <ayoub@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 03:31:24 by ael-mota          #+#    #+#             */
/*   Updated: 2026/12/21 04:02:34 by ayoub            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	ft_rev_rotate(t_node **stack)
{
	*stack = (*stack)->prev;
}

void	rra(t_node **a, t_config *cfg)
{
	if (a != NULL && *a != NULL && (*a)->prev != *a)
	{
		ft_rev_rotate(a);
		write(1, "rra\n", 4);
		cfg->ops.rra++;
		cfg->ops.total++;
	}
}

void	rrb(t_node **b, t_config *cfg)
{
	if (b != NULL && *b != NULL && (*b)->prev != *b)
	{
		ft_rev_rotate(b);
		write(1, "rrb\n", 4);
		cfg->ops.rrb++;
		cfg->ops.total++;
	}
}

void	rrr(t_node **a, t_node **b, t_config *cfg)
{
	int	rotated;

	rotated = 0;
	if (a != NULL && *a != NULL && (*a)->prev != *a)
	{
		ft_rev_rotate(a);
		rotated = 1;
	}
	if (b != NULL && *b != NULL && (*b)->prev != *b)
	{
		ft_rev_rotate(b);
		rotated = 1;
	}
	if (rotated == 1)
	{
		write(1, "rrr\n", 4);
		cfg->ops.rrr++;
		cfg->ops.total++;
	}
}
