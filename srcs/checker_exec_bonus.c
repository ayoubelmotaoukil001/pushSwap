/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_exec_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoub <ayoub@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2027/01/01 02:22:35 by ayoub             #+#    #+#             */
/*   Updated: 2027/01/01 02:25:32 by ayoub            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap_bonus.h"

static void	swap_ls(t_node **stack)
{
	t_node	*first;
	t_node	*sec;
	int		temp;
	int		ti;

	if (!stack || !(*stack) || (*stack)->next == (*stack))
		return ;
	first = (*stack);
	sec = (*stack)->next;
	temp = first->value;
	first->value = sec->value;
	sec->value = temp;
	ti = first->index;
	first->index = sec->index;
	sec->index = ti;
}

static void	push(t_node **dst, t_node **src)
{
	t_node	*temp;

	if (!src || !(*src) || !dst)
		return ;
	temp = *src;
	if (temp->next == temp)
		*src = NULL;
	else
	{
		temp->prev->next = temp->next;
		temp->next->prev = temp->prev;
		*src = temp->next;
	}
	temp->next = temp;
	temp->prev = temp;
	if (*dst != NULL)
	{
		temp->next = *dst;
		temp->prev = (*dst)->prev;
		(*dst)->prev->next = temp;
		(*dst)->prev = temp;
	}
	*dst = temp;
}

static void	ft_rotate(t_node **stack)
{
	if (!stack || !(*stack) || (*stack)->next == *stack)
		return ;
	*stack = (*stack)->next;
}

static void	ft_rev_rotate(t_node **stack)
{
	if (!stack || !(*stack) || (*stack)->prev == *stack)
		return ;
	*stack = (*stack)->prev;
}

int	checker_exec_bonus(char *flag, t_node **a, t_node **b)
{
	if (!flag)
		return (-1);
	if (ft_strcmp(flag, "sa") == 0 || ft_strcmp(flag, "ss") == 0)
		swap_ls(a);
	if (ft_strcmp(flag, "sb") == 0 || ft_strcmp(flag, "ss") == 0)
		swap_ls(b);
	else if (ft_strcmp(flag, "pa") == 0)
		push(a, b);
	else if (ft_strcmp(flag, "pb") == 0)
		push(b, a);
	else if (ft_strcmp(flag, "ra") == 0 || ft_strcmp(flag, "rr") == 0)
		ft_rotate(a);
	else if (ft_strcmp(flag, "rb") == 0)
		ft_rotate(b);
	else if (ft_strcmp(flag, "rra") == 0 || ft_strcmp(flag, "rrr") == 0)
		ft_rev_rotate(a);
	else if (ft_strcmp(flag, "rrb") == 0)
		ft_rev_rotate(b);
	else if (ft_strcmp(flag, "sa") != 0)
		return (-1);
	if (ft_strcmp(flag, "rr") == 0)
		ft_rotate(b);
	else if (ft_strcmp(flag, "rrr") == 0)
		ft_rev_rotate(b);
	return (0);
}
