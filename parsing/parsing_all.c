/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_all.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eabdulla <eabdulla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 12:15:33 by jaboulka          #+#    #+#             */
/*   Updated: 2026/12/23 23:24:37 by eabdulla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	main_helper_ps(char **av, t_all *pswap)
{
	int		i;

	i = 1;
	while (av[i])
	{
		if (!parsing_ps(av, &i, pswap))
			return (0);
		i++;
	}
	if (!check_dup(pswap->a.head))
		return (0);
	if (pswap->a.size < 2 || pswap->no_print)
		return (1);
	assign_index(&pswap->a);
	disorder_ps(pswap);
	call_flags(pswap);
	if (pswap->bench == 1)
		bench_ps(pswap);
	return (1);
}

static void	free_splits(char **splited)
{
	int	i;

	if (!splited)
		return ;
	i = 0;
	while (splited[i])
	{
		free(splited[i]);
		i++;
	}
	free(splited);
}

static int	parsing_int_ps(t_all *pswap, char **splited, long *res)
{
	t_list	*temp;
	int		j;

	j = 0;
	if (!splited || !splited[0])
		return (0);
	while (splited[j])
	{
		if (!atoi_ps(splited[j], res))
			return (0);
		temp = lstnew_ps((int)*res);
		if (!temp)
			return (0);
		lstadd_back_ps(pswap, temp);
		j++;
	}
	return (1);
}

int	parsing_ps(char **av, int *i, t_all *pswap)
{
	long	res;
	char	**splited;

	if (av[*i][0] == '-' && av[*i][1] == '-')
	{
		if (!check_flags(av[*i], pswap))
			return (0);
	}
	else
	{
		splited = split_ps(av[*i], ' ');
		if (!parsing_int_ps(pswap, splited, &res))
			return (free_splits(splited), 0);
		free_splits(splited);
	}
	return (1);
}
