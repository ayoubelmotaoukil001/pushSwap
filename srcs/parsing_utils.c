/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoub <ayoub@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 11:46:22 by sel-khya          #+#    #+#             */
/*   Updated: 2026/12/30 15:43:19 by ayoub            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	set_strategy(char **argv, t_config *cfg)
{
	if (cfg->strategy != START_NONE)
		return (-1);
	if (ft_strcmp(*argv, "--simple") == 0)
		cfg->strategy = START_SIMPLE;
	else if (ft_strcmp(*argv, "--medium") == 0)
		cfg->strategy = START_MEDIUM;
	else if (ft_strcmp(*argv, "--complex") == 0)
		cfg->strategy = START_COMPLEX;
	else if (ft_strcmp(*argv, "--adaptive") == 0)
		cfg->strategy = START_ADAPTIVE;
	else
		return (-1);
	return (1);
}

void	free_tokens(char **tokens)
{
	int	i;

	if (!tokens)
		return ;
	i = 0;
	while (tokens[i])
	{
		free(tokens[i]);
		i++;
	}
	free(tokens);
}

int	is_valid_syntax(char *str_num)
{
	int	i;

	if (!str_num)
		return (0);
	i = 0;
	if (str_num[i] == '-' || str_num[i] == '+')
		i++;
	if (str_num[i] == '\0')
		return (0);
	while (str_num[i])
	{
		if (str_num[i] < '0' || str_num[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

int	has_duplicate(t_node *stack_a, int nb)
{
	t_node	*curr;

	if (!stack_a)
		return (0);
	if (stack_a->value == nb)
		return (1);
	curr = stack_a->next;
	while (curr != stack_a)
	{
		if (curr->value == nb)
			return (1);
		curr = curr->next;
	}
	return (0);
}

long	ft_atol(const char *str_num)
{
	long	res;
	int		sign;
	int		i;

	res = 0;
	sign = 1;
	i = 0;
	if (str_num[i] == '-' || str_num[i] == '+')
	{
		if (str_num[i] == '-')
			sign = -1;
		i++;
	}
	while (str_num[i])
	{
		res = (res * 10) + (str_num[i] - '0');
		if (res * sign > INT_MAX || res * sign < INT_MIN)
			return (res * sign);
		i++;
	}
	return (res * sign);
}
