/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops_push.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoub <ayoub@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 04:08:15 by ayoub             #+#    #+#             */
/*   Updated: 2026/12/21 08:31:24 by ayoub            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void pa(t_node **a , t_node **b)
    {
        if (!b || !(*b))
        {
            return  ;
        }
         t_node *tmp = (*b) ;
        
        if (tmp->next == tmp)
        {
            *b = NULL ;
        }
        else{
        t_node  *b4tmp = tmp->prev ;
        t_node *aftemp = tmp->next ;
        
        b4tmp->next = aftemp ;
        aftemp->prev= b4tmp ;
        *b = aftemp ;
        
        
        }
        if (*a == NULL)
        {
            tmp->prev = tmp ;
            tmp->next = tmp ;
            *a= tmp ;
        }
        else 
        {
            (*a)->next= tmp;
            tmp->prev = (*a) ;
            t_node *afa ;
            afa = (*a)->prev ;
            tmp->prev= afa ;
            afa->next = tmp ;
            *a=tmp ;
            
        }
        write(1,"pa\n",3);
        
        

        
        
    }