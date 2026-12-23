/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rev_rotate_op.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaboulka <jaboulka@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 16:56:44 by jaboulka          #+#    #+#             */
/*   Updated: 2026/12/23 17:20:22 by jaboulka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	rev_rotate_ps(t_stack *s)
{
	if (!(s->head) || !(s->head->next))
		return ;
	s->tail = s->tail->prev;
	s->tail->next->next = s->head;
	s->head->prev = s->tail->next;
	s->head = s->tail->next;
	s->tail->next->prev = NULL;
	s->tail->next = NULL;
}

void	rra(t_all *pswap)
{
	rev_rotate_ps(&pswap->a);
	pswap->op.rra++;
	if (!pswap->no_print)
		write(1, "rra\n", 4);
}

void	rrb(t_all *pswap)
{
	rev_rotate_ps(&pswap->b);
	pswap->op.rrb++;
	if (!pswap->no_print)
		write(1, "rrb\n", 4);
}

void	rrr(t_all *pswap)
{
	rev_rotate_ps(&pswap->a);
	rev_rotate_ps(&pswap->b);
	pswap->op.rrr++;
	if (!pswap->no_print)
		write(1, "rrr\n", 4);
}
