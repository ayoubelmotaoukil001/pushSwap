/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_init.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoub <ayoub@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 08:12:49 by ael-mota          #+#    #+#             */
/*   Updated: 2026/12/18 10:48:54 by ayoub            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_node	*ft_add_node(int value)
{
	t_node	*node;

	node = malloc(sizeof(t_node));
	if (!node)
		return (NULL);
	node->value = value;
	node->next = NULL;
	node->prev = NULL;
	node->index = 0;
	return (node);
}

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

void	ft_free_stack(t_node **stack)
{
	t_node	*curr;
	t_node	*next;

	if (!stack || !(*stack))
		return ;
	curr = *stack;
	while (curr->next != *stack)
	{
		next = curr->next;
		free(curr);
		curr = next;
	}
	free(curr);
	*stack = NULL;
}
