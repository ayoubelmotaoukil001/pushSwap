/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_bench.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoub <ayoub@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:34:27 by sel-khya          #+#    #+#             */
/*   Updated: 2026/12/31 22:46:57 by ayoub            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	print_strategy(t_config *cfg, double dis, int size);
static void	print_adaptive_strategy(double dis, int size);
static void	ft_putnbr_fd(int n, int fd);
static void	print_ops(t_config *cfg);

void	print_bench(double dis, t_config *cfg, int size)
{
	int	scaled;
	int	fraction;

	if (!cfg || !cfg->bench)
		return ;
	scaled = (int)(dis * 10000.0 + 0.5);
	write(2, "[bench] disorder: ", sizeof("[bench] disorder: ") - 1);
	ft_putnbr_fd(scaled / 100, 2);
	write(2, ".", 1);
	fraction = scaled % 100;
	if (fraction < 10)
		write(2, "0", 1);
	ft_putnbr_fd(fraction, 2);
	write(2, "%\n", 2);
	print_strategy(cfg, dis, size);
	print_ops(cfg);
	write(2, " rrb: ", sizeof(" rrb: ") - 1);
	ft_putnbr_fd(cfg->ops.rrb, 2);
	write(2, " rrr: ", sizeof(" rrr: ") - 1);
	ft_putnbr_fd(cfg->ops.rrr, 2);
	write(2, "\n", 1);
}

static void	print_adaptive_strategy(double dis, int size)
{
	if (dis < 0.2 && size <= 50)
		write(2, "O(n²)\n", sizeof("O(n²)\n") - 1);
	else if (dis < 0.5)
		write(2, "O(n√n)\n", sizeof("O(n√n)\n") - 1);
	else
		write(2, "O(n log n)\n", sizeof("O(n log n)\n") - 1);
}

static void	print_strategy(t_config *cfg, double dis, int size)
{
	if (!cfg)
		return ;
	if (cfg->strategy == START_ADAPTIVE)
	{
		write(2, "[bench] strategy: Adaptive / ",
			sizeof("[bench] strategy: Adaptive / ") - 1);
		print_adaptive_strategy(dis, size);
	}
	else if (cfg->strategy == START_SIMPLE)
		write(2, "[bench] strategy: Simple / O(n²)\n",
			sizeof("[bench] strategy: Simple / O(n²)\n") - 1);
	else if (cfg->strategy == START_MEDIUM)
		write(2, "[bench] strategy: Medium / O(n√n)\n",
			sizeof("[bench] strategy: Medium / O(n√n)\n") - 1);
	else if (cfg->strategy == START_COMPLEX)
		write(2, "[bench] strategy: Complex / O(n log n)\n",
			sizeof("[bench] strategy: Complex / O(n log n)\n") - 1);
}

static void	ft_putnbr_fd(int n, int fd)
{
	long long	num;
	char		digit;

	num = n;
	if (num < 0)
	{
		write(fd, "-", 1);
		num = -num;
	}
	if (num >= 10)
		ft_putnbr_fd((int)(num / 10), fd);
	digit = (num % 10) + '0';
	write(fd, &digit, 1);
}

static void	print_ops(t_config *cfg)
{
	if (!cfg || !cfg->bench)
		return ;
	write(2, "[bench] total_ops: ", sizeof("[bench] total_ops: ") - 1);
	ft_putnbr_fd(cfg->ops.total, 2);
	write(2, "\n", 1);
	write(2, "[bench] sa: ", sizeof("[bench] sa: ") - 1);
	ft_putnbr_fd(cfg->ops.sa, 2);
	write(2, " sb: ", sizeof(" sb: ") - 1);
	ft_putnbr_fd(cfg->ops.sb, 2);
	write(2, " ss: ", sizeof(" ss: ") - 1);
	ft_putnbr_fd(cfg->ops.ss, 2);
	write(2, " pa: ", sizeof(" pa: ") - 1);
	ft_putnbr_fd(cfg->ops.pa, 2);
	write(2, " pb: ", sizeof(" pb: ") - 1);
	ft_putnbr_fd(cfg->ops.pb, 2);
	write(2, "\n", 1);
	write(2, "[bench] ra: ", sizeof("[bench] ra: ") - 1);
	ft_putnbr_fd(cfg->ops.ra, 2);
	write(2, " rb: ", sizeof(" rb: ") - 1);
	ft_putnbr_fd(cfg->ops.rb, 2);
	write(2, " rr: ", sizeof(" rr: ") - 1);
	ft_putnbr_fd(cfg->ops.rr, 2);
	write(2, " rra: ", sizeof(" rra: ") - 1);
	ft_putnbr_fd(cfg->ops.rra, 2);
}
