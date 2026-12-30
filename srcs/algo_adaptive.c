/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_adaptive.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoub <ayoub@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 02:32:00 by ael-mota          #+#    #+#             */
/*   Updated: 2026/12/30 11:08:06 by ayoub            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

double	compute_disorder(t_node *a)
{
	double	miss;
	double	paires;
	t_node	*curr;
	t_node	*cmp;

	if (!a || ft_lssize(a) <= 1)
		return (0);
	miss = 0;
	paires = 0;
	curr = a;
	while (curr->next != a)
	{
		cmp = curr->next;
		while (cmp != a)
		{
			paires++;
			if (curr->value > cmp->value)
				miss++;
			cmp = cmp->next;
		}
		curr = curr->next;
	}
	return (miss / paires);
}
void adaptive(t_node **a , t_node **b)
{
    double dis = compute_disorder((*a)) ;
    if (dis <=0.2)
    {
        simple(a,b) ;
    }
    else if (dis >0.2 && dis <= 0.5)
    {
        medium(a,b) ;   
    }
    else
    {
        complex(a,b) ;
    }
    
    
    
}