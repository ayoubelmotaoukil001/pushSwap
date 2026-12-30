/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_push.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoub <ayoub@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 04:08:15 by ael-mota          #+#    #+#             */
/*   Updated: 2026/12/21 11:20:38 by ayoub            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push(t_node **dst, t_node **src)
{
	t_node	*temp;

	temp = *src;
	if (temp->next == temp)
		*src = NULL;
	else
	{
		temp->prev->next = temp->next;
		temp->next->prev = temp->prev;
		*src = temp->next;
	}
	if (*dst == NULL)
	{
		temp->next = temp;
		temp->prev = temp;
	}
	else
	{
		temp->next = *dst;
		temp->prev = (*dst)->prev;
		(*dst)->prev->next = temp;
		(*dst)->prev = temp;
	}
	*dst = temp;
}

void	pa(t_node **a, t_node **b, t_config *cfg)
{
	if (!b || !(*b) || !a)
		return ;
	push(a, b);
	write(1, "pa\n", 3);
	cfg->ops.pa++;
	cfg->ops.total++;
}

void	pb(t_node **a, t_node **b, t_config *cfg)
{
	if (!a || !(*a) || !b)
		return ;
	push(b, a);
	write(1, "pb\n", 3);
	cfg->ops.pb++;
	cfg->ops.total++;
}
