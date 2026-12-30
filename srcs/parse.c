/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sel-khya <sel-khya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 10:31:31 by sel-khya          #+#    #+#             */
/*   Updated: 2026/12/23 10:49:50 by sel-khya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"


int parse_flags(int argc, char **argv, t_config *cfg)
{
    int         i;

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

int parse_args(int argc, char **argv, int start, t_node **start_a)
{
    char        **tokens;
    int         i;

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
	int                j;
	long            num;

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
		if (append_tokens(start_a, (int)num) == -1)
			return (-1);
		j++;
	}
	return (0);
}

int	append_tokens(t_node **start, int value)
{
	t_node		*new_node;
	t_node		*last;
	
	if (!start)
		return (-1);
	new_node = ft_add_node(value);
	if(!new_node)
		return (-1);
	if (!*start) // list is empty
    {
		new_node->next = new_node;
		new_node->prev = new_node;
		*start = new_node;
		return (1);
    }
	// list is not empty;
	last = (*start)->prev;
	new_node->next = *start;
	new_node->prev = last;
	last->next = new_node;
	(*start)->prev = new_node;

	return (1);
}