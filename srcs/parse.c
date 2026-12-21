/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoub <ayoub@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 09:46:00 by ael-mota          #+#    #+#             */
/*   Updated: 2026/12/20 23:51:10 by ayoub            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"
#include "push_swap.h"

int	ft_is_valid_number(const char *str)
{
	int	i;

	if (!str)
		return (0);
	i = 0;
	if (str[i] == '+' || str[i] == '-')
		i++;
	if (str[i] == '\0')
		return (0);
	while (str[i] != '\0')
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

long	ft_atol(const char *str)
{
	size_t	i;
	int		sign;
	long	res;
	int		digits;

	i = 0;
	sign = 1;
	res = 0;
	digits = 0;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (ft_isdigit(str[i]))
	{
		res = (res * 10) + (str[i++] - '0');
		digits++;
		if (digits > 11)
			return (2147483648L);
	}
	return (res * sign);
}

void	ft_free_split(char **split)
{
	int	i;

	if (split == NULL)
		return ;
	i = 0;
	while (split[i] != NULL)
	{
		free(split[i]);
		i++;
	}
	free(split);
}

int	ft_check_duplicates(t_node *stack, int num)
{
	t_node	*curr;

	if (!stack)
		return (0);
	if (stack->value == num)
		return (1);
	curr = stack->next;
	while (curr != stack)
	{
		if (curr->value == num)
			return (1);
		curr = curr->next;
	}
	return (0);
}

int	ft_parse_args(int argc, char **argv, t_node **a)
{
	int		i;
	int		j;
	char	**nums;
	long	n;

	i = 1;
	while (i < argc)
	{
		j = 0;
		nums = ft_split(argv[i], ' ');
		if (!nums || !nums[0])
		{
			ft_free_stack(a);
			ft_free_split(nums);
			return (0);
		}
		while (nums[j] != NULL)
		{
			if (!ft_is_valid_number(nums[j]))
			{
				ft_free_stack(a);
				ft_free_split(nums);
				return (0);
			}
			n = ft_atol(nums[j]);
			if (n > INT_MAX || n < INT_MIN || ft_check_duplicates(*a, (int)n))
			{
				ft_free_split(nums);
				ft_free_stack(a);
				return (0);
			}
			ft_add_back(a, ft_add_node((int)n));
			j++;
		}
		ft_free_split(nums);
		i++;
	}
	return (1);
}
