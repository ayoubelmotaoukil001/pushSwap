/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_complex.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoub <ayoub@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 02:32:00 by ael-mota          #+#    #+#             */
/*   Updated: 2026/12/30 07:58:50 by ayoub            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	get_size_of_number(int n)
{
	int	i;

	i = 0;
	while (n != 0)
	{
		n = n / 2;
		i++;
	}
	return (i);
}

void	radix_sort(t_node **a, t_node **b)
{
	int	size;
	int	i;
	int	h;

	if (!a || !b || !*a || ft_is_sorted(*a))
		return ;
	index_stack(*a);
	size = ft_lssize(*a);
	i = 0;
	while (i < get_size_of_number(size - 1))
	{
		h = 0;
		while (h < size)
		{
			if ((((*a)->index >> i) & 1) == 1)
				ra(a);
			else
				pb(a, b);
			h++;
		}
		while (*b)
			pa(a, b);
		i++;
	}
}
