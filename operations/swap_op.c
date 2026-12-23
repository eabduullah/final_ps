/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap_op.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eabdulla <eabdulla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 11:44:39 by jaboulka          #+#    #+#             */
/*   Updated: 2026/12/23 23:17:28 by eabdulla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	swap_ps(t_stack *s)
{
	int	temp;

	if (!s->head || !(s->head->next))
		return ;
	temp = s->head->next->content;
	s->head->next->content = s->head->content;
	s->head->content = temp;
	temp = s->head->next->index;
	s->head->next->index = s->head->index;
	s->head->index = temp;
}

void	sa(t_all *pswap)
{
	swap_ps(&pswap->a);
	pswap->op.sa++;
	if (!pswap->no_print)
		write(1, "sa\n", 3);
}

void	sb(t_all *pswap)
{
	swap_ps(&pswap->b);
	pswap->op.sb++;
	if (!pswap->no_print)
		write(1, "sb\n", 3);
}

void	ss(t_all *pswap)
{
	swap_ps(&pswap->a);
	swap_ps(&pswap->b);
	pswap->op.ss++;
	if (!pswap->no_print)
		write(1, "ss\n", 3);
}
