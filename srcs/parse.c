/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ael-mota <ael-mota@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 10:31:31 by sel-khya          #+#    #+#             */
/*   Updated: 2026/12/30 17:52:17 by ael-mota         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	parse_flags(int argc, char **argv, t_config *cfg)
{
	int	i;

	cfg->strategy = START_NONE;
	cfg->bench = 0;
	i = 1;
	while (i < argc && argv[i][0] == '-' && argv[i][1] == '-')
	{
		if (ft_strcmp(argv[i], "--bench") == 0)
		{
			if (cfg->bench)
				return (-1);
			cfg->bench = 1;
		}
		else if (set_strategy(&argv[i], cfg) == -1)
			return (-1);
		i++;
	}
	if (cfg->strategy == START_NONE)
		cfg->strategy = START_ADAPTIVE;
	return (i);
}

int	parse_args(int argc, char **argv, int start, t_node **start_a)
{
	char	**tokens;
	int		i;

	if (start >= argc)
		return (-1);
	i = start;
	while (i < argc)
	{
		tokens = ft_split(argv[i], ' ');
		if (!tokens || !tokens[0])
		{
			free_tokens(tokens);
			return (-1);
		}
		if (process_tokens(tokens, start_a) == -1)
		{
			free_tokens(tokens);
			return (-1);
		}
		free_tokens(tokens);
		i++;
	}
	return (0);
}

int	process_tokens(char **tokens, t_node **start_a)
{
	int		j;
	long	num;
	t_node	*new_node;

	j = 0;
	while (tokens[j])
	{
		if (!is_valid_syntax(tokens[j]))
			return (-1);
		num = ft_atol(tokens[j]);
		if (num < INT_MIN || num > INT_MAX)
			return (-1);
		if (has_duplicate(*start_a, (int)num))
			return (-1);
		new_node = ft_add_node((int)num);
		if (!new_node)
			return (-1);
		ft_add_back(start_a, new_node);
		j++;
	}
	return (0);
}
