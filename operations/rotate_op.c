/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate_op.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaboulka <jaboulka@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 10:24:45 by jaboulka          #+#    #+#             */
/*   Updated: 2026/12/23 17:20:05 by jaboulka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	rotate_ps(t_stack *s)
{
	if (!(s->head) || !(s->head->next))
		return ;
	s->head = s->head->next;
	s->head->prev->prev = s->tail;
	s->tail->next = s->head->prev;
	s->tail = s->head->prev;
	s->head->prev->next = NULL;
	s->head->prev = NULL;
}

void	ra(t_all *pswap)
{
	rotate_ps(&pswap->a);
	pswap->op.ra++;
	if (!pswap->no_print)
		write(1, "ra\n", 3);
}

void	rb(t_all *pswap)
{
	rotate_ps(&pswap->b);
	pswap->op.rb++;
	if (!pswap->no_print)
		write(1, "rb\n", 3);
}

void	rr(t_all *pswap)
{
	rotate_ps(&pswap->a);
	rotate_ps(&pswap->b);
	pswap->op.rr++;
	if (!pswap->no_print)
		write(1, "rr\n", 3);
}
