/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoub <ayoub@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/23 09:29:11 by sel-khya          #+#    #+#             */
/*   Updated: 2026/12/30 16:45:20 by ayoub            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	run_strategy(t_node **a, t_node **b, t_config *cfg)
{
	if (cfg->strategy == START_SIMPLE)
		simple(a, b, cfg);
	else if (cfg->strategy == START_MEDIUM)
		medium(a, b, cfg);
	else if (cfg->strategy == START_COMPLEX)
		complex(a, b, cfg);
	else
		adaptive(a, b, cfg);
}

int	main(int argc, char **argv)
{
	t_node		*stack_a;
	t_node		*stack_b;
	t_config	cfg;
	double		disorder;

	if (argc == 1)
		return (0);
	ft_bzero(&cfg, sizeof(cfg));
	stack_a = NULL;
	stack_b = NULL;
	if (stack_init(argc, argv, &stack_a, &cfg) == -1)
	{
		write(2, "Error\n", 6);
		return (1);
	}
	if (cfg.strategy == START_NONE)
		cfg.strategy = START_ADAPTIVE;
	disorder = compute_disorder(stack_a);
	if (!ft_is_sorted(stack_a))
		run_strategy(&stack_a, &stack_b, &cfg);
	if (cfg.bench)
		print_bench(disorder, &cfg, ft_lssize(stack_a));
	ft_free_stack(&stack_a);
	return (0);
}
