/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pushSwap.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ayoub <ayoub@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 06:56:28 by ael-mota          #+#    #+#             */
/*   Updated: 2026/12/18 09:29:39 by ayoub            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSHSWAP_H
# define PUSHSWAP_H

# include "libft/libft.h"
# include <limits.h>

typedef struct s_node
{
	int				value;
	int				index;
	struct s_node	*next;
	struct s_node	*prev;
}	t_node;

/* parsing.c */
int		ft_is_valid_number(const char *str);
long	ft_atol(const char *str);
void	ft_free_split(char **split);
int		ft_check_duplicates(t_node *stack, int num);
int		ft_parse_args(int argc, char **argv, t_node **a);

#endif
