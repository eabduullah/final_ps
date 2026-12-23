/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaboulka <jaboulka@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 01:56:49 by eabdulla          #+#    #+#             */
/*   Updated: 2026/12/22 20:50:38 by jaboulka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	sort_simple(t_all *pswap)
{
	int	target;
	int	position;

	assign_index(&pswap->a);
	if (is_sorted(&pswap->a))
		return ;
	target = 0;
	while (pswap->a.size > 3)
	{
		position = find_position(&pswap->a, target);
		bring_to_top(pswap, position);
		pb(pswap);
		target++;
	}
	if (pswap->a.size == 2)
		sa(pswap);
	else if (pswap->a.size == 3)
		sort_three(pswap);
	while (pswap->b.size > 0)
		pa(pswap);
}
