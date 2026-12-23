/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algo_helpers.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaboulka <jaboulka@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 03:01:40 by eabdulla          #+#    #+#             */
/*   Updated: 2026/12/22 20:51:22 by jaboulka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	find_position(t_stack *s, int target_index)
{
	t_list	*node;
	int		position;

	node = s->head;
	position = 0;
	while (node)
	{
		if (node->index == target_index)
			return (position);
		position++;
		node = node->next;
	}
	return (-1);
}

void	assign_index(t_stack *a)
{
	t_list	*cur;
	t_list	*other;
	int		count;

	cur = a->head;
	while (cur)
	{
		count = 0;
		other = a->head;
		while (other)
		{
			if (other->content < cur->content)
				count++;
			other = other->next;
		}
		cur->index = count;
		cur = cur->next;
	}
}

void	bring_to_top(t_all *pswap, int pos)
{
	int	size;

	size = pswap->a.size;
	if (pos <= size / 2)
	{
		while (pos > 0)
		{
			ra(pswap);
			pos--;
		}
	}
	else
	{
		while (size > pos)
		{
			rra(pswap);
			pos++;
		}
	}
}

void	bring_to_top_b(t_all *pswap, int pos)
{
	int	size;

	size = pswap->b.size;
	if (pos <= size / 2)
	{
		while (pos > 0)
		{
			rb(pswap);
			pos--;
		}
	}
	else
	{
		while (size > pos)
		{
			rrb(pswap);
			pos++;
		}
	}
}
