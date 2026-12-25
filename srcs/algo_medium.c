/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoub <ayoub@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 02:32:00 by ael-mota          #+#    #+#             */
/*   Updated: 2026/12/25 17:19:35 by ayoub            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	index_stack(t_node *stack)
{
	t_node	*curr;
	t_node	*cmp;
	int		index;
	int		i;
	int		j;

	if (!stack)
		return ;
	curr = stack;
	i = 0;
	while (i <= ft_lssize(stack) - 1)
	{
		cmp = stack;
		index = 0;
		j = 0;
		while (j <= ft_lssize(stack) - 1)
		{
			if (curr->value > cmp->value)
				index++;
			cmp = cmp->next;
			j++;
		}
		i++;
		curr->index = index;
		curr = curr->next;
	}
}
