/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaboulka <jaboulka@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 20:42:25 by eabdulla          #+#    #+#             */
/*   Updated: 2026/12/22 20:51:30 by jaboulka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	pull_back(t_all *pswap)
{
	int	target;

	target = pswap->b.size - 1;
	while (pswap->b.size)
	{
		bring_to_top_b(pswap, find_position(&pswap->b, target));
		pa(pswap);
		target--;
	}
}

static int	ft_sqrt(int n)
{
	int	i;

	i = 1;
	while (i <= n / i)
		i++;
	return (i - 1);
}

void	sort_medium(t_all *pswap)
{
	int	chunk;
	int	limit;
	int	pushed;

	assign_index(&pswap->a);
	if (is_sorted(&pswap->a) || small_sort(pswap))
		return ;
	chunk = ft_sqrt(pswap->a.size);
	limit = chunk;
	pushed = 0;
	while (pswap->a.size)
	{
		if (pswap->a.head->index < limit)
		{
			pushed++;
			pb(pswap);
			if (pswap->b.head->index < limit - chunk / 2)
				rb(pswap);
			if (pushed == limit)
				limit += chunk;
		}
		else
			ra(pswap);
	}
	pull_back(pswap);
}
