/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eabdulla <eabdulla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 09:13:28 by eabdulla          #+#    #+#             */
/*   Updated: 2026/12/23 23:50:12 by eabdulla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	push_zeros(t_all *pswap, int k)
{
	int	size;

	size = pswap->a.size;
	while (size > 0)
	{
		if (((pswap->a.head->index >> k) & 1) == 0)
			pb(pswap);
		else
			ra(pswap);
		size--;
	}
}

static void	pull_ones(t_all *pswap, int k, int max_bits)
{
	int	size;

	size = pswap->b.size;
	while (size > 0)
	{
		if (k == max_bits - 1 || ((pswap->b.head->index >> (k + 1)) & 1))
			pa(pswap);
		else
			rb(pswap);
		size--;
	}
}

static void	sorting(t_all *pswap, int max_bits)
{
	int	k;

	k = 0;
	while (max_bits > k)
	{
		push_zeros(pswap, k);
		pull_ones(pswap, k, max_bits);
		k++;
	}
}

static int	get_max_bits(int max_index)
{
	int	bits;

	bits = 0;
	while ((max_index >> bits) != 0)
		bits++;
	return (bits);
}

void	sort_complex(t_all *pswap)
{
	int	max_bits;

	assign_index(&pswap->a);
	if (is_sorted(&pswap->a) || small_sort(pswap))
		return ;
	max_bits = get_max_bits(pswap->a.size - 1);
	sorting(pswap, max_bits);
}
