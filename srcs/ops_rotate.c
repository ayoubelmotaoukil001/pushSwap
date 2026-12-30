/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_rotate.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoub <ayoub@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 03:31:24 by ael-mota          #+#    #+#             */
/*   Updated: 2026/12/21 04:00:02 by ayoub            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	ft_rotate(t_node **stack)
{
	*stack = (*stack)->next;
}

void	ra(t_node **a, t_config *cfg)
{
	if (a != NULL && *a != NULL && (*a)->next != *a)
	{
		ft_rotate(a);
		write(1, "ra\n", 3);
		cfg->ops.ra++;
		cfg->ops.total++;
	}
}

void	rb(t_node **b, t_config *cfg)
{
	if (b != NULL && *b != NULL && (*b)->next != *b)
	{
		ft_rotate(b);
		write(1, "rb\n", 3);
		cfg->ops.rb++;
		cfg->ops.total++;
	}
}

void	rr(t_node **a, t_node **b, t_config *cfg)
{
	int	rotated;

	rotated = 0;
	if (a != NULL && *a != NULL && (*a)->next != *a)
	{
		ft_rotate(a);
		rotated = 1;
	}
	if (b != NULL && *b != NULL && (*b)->next != *b)
	{
		ft_rotate(b);
		rotated = 1;
	}
	if (rotated == 1)
	{
		write(1, "rr\n", 3);
		cfg->ops.rr++;
		cfg->ops.total++;
	}
}
