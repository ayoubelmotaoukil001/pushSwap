/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoub <ayoub@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 02:32:00 by ael-mota          #+#    #+#             */
/*   Updated: 2027/01/01 03:34:08 by ayoub            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap_bonus.h"

static int	ft_print_err(t_node **a, t_node **b)
{
	ft_free_stack(a);
	ft_free_stack(b);
	write(2, "Error\n", 6);
	return (1);
}

static int	read_exec(t_node **a, t_node **b)
{
	char	buff[5];
	char	c;
	int		i;
	ssize_t	t;

	i = 0;
	t = read(0, &c, 1);
	while (t > 0)
	{
		if (c == '\n')
		{
			buff[i] = '\0';
			if (checker_exec_bonus(buff, a, b) == -1)
				return (-1);
			i = 0;
		}
		else if (i >= 4)
			return (-1);
		else
			buff[i++] = c;
		t = read(0, &c, 1);
	}
	if (t < 0 || i > 0)
		return (-1);
	return (0);
}

int	main(int argc, char **argv)
{
	t_node	*a;
	t_node	*b;

	a = NULL;
	b = NULL;
	if (argc == 1)
		return (0);
	if (parse_args(argc, argv, 1, &a) == -1)
		return (ft_print_err(&a, &b));
	if (read_exec(&a, &b) == -1)
		return (ft_print_err(&a, &b));
	if (!b && ft_is_sorted(a))
		write(1, "OK\n", 3);
	else
		write(1, "KO\n", 3);
	ft_free_stack(&a);
	ft_free_stack(&b);
	return (0);
}
