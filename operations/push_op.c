/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_op.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaboulka <jaboulka@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 14:17:32 by jaboulka          #+#    #+#             */
/*   Updated: 2026/12/23 17:20:31 by jaboulka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	push_ps(t_stack *from, t_stack *to)
{
	t_list	*temp;

	if (!(from->head))
		return ;
	temp = to->head;
	to->head = from->head;
	from->head = from->head->next;
	if (from->head)
		from->head->prev = NULL;
	else
		from->tail = NULL;
	to->head->next = temp;
	if (temp)
		temp->prev = to->head;
	else
		to->tail = to->head;
	to->size++;
	from->size--;
}

void	pa(t_all *pswap)
{
	push_ps(&pswap->b, &pswap->a);
	pswap->op.pa++;
	if (!pswap->no_print)
		write(1, "pa\n", 3);
}

void	pb(t_all *pswap)
{
	push_ps(&pswap->a, &pswap->b);
	pswap->op.pb++;
	if (!pswap->no_print)
		write(1, "pb\n", 3);
}
