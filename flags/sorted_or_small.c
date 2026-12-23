/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sorted_or_small.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaboulka <jaboulka@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 03:01:40 by eabdulla          #+#    #+#             */
/*   Updated: 2026/12/22 19:21:37 by jaboulka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	is_sorted(t_stack *a)
{
	t_list	*node;

	node = a->head;
	while (node && node->next)
	{
		if (node->content > node->next->content)
			return (0);
		node = node->next;
	}
	return (1);
}

void	sort_three(t_all *pswap)
{
	int	x;
	int	y;
	int	z;

	x = pswap->a.head->index;
	y = pswap->a.head->next->index;
	z = pswap->a.tail->index;
	if (x > y && x > z)
		ra(pswap);
	else if (y > x && y > z)
		rra(pswap);
	if (pswap->a.head->index > pswap->a.head->next->index)
		sa(pswap);
}

int	small_sort(t_all *pswap)
{
	if (pswap->a.size > 5)
		return (0);
	sort_simple(pswap);
	return (1);
}
