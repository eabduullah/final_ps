/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_freeyer.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaboulka <jaboulka@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:42:38 by jaboulka          #+#    #+#             */
/*   Updated: 2026/12/23 17:18:28 by jaboulka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	all_init(t_all *pswap)
{
	pswap->a.size = 0;
	pswap->b.size = 0;
	pswap->a.head = NULL;
	pswap->b.head = NULL;
	pswap->a.tail = NULL;
	pswap->b.tail = NULL;
	pswap->levels = ADAPTIVE;
	pswap->disorder = 0.0;
	pswap->no_print = 0;
	pswap->op.pa = 0;
	pswap->op.pb = 0;
	pswap->op.ra = 0;
	pswap->op.rb = 0;
	pswap->op.rr = 0;
	pswap->op.rra = 0;
	pswap->op.rrb = 0;
	pswap->op.rrr = 0;
	pswap->op.sa = 0;
	pswap->op.sb = 0;
	pswap->op.ss = 0;
	pswap->bench = 0;
}

void	freeyer_ps(t_all *pswap)
{
	t_list	*tmp;

	if (!pswap)
		return ;
	while (pswap->a.head)
	{
		tmp = pswap->a.head->next;
		free(pswap->a.head);
		pswap->a.head = tmp;
	}
	while (pswap->b.head)
	{
		tmp = pswap->b.head->next;
		free(pswap->b.head);
		pswap->b.head = tmp;
	}
	pswap->a.tail = NULL;
	pswap->b.tail = NULL;
	pswap->a.size = 0;
	pswap->b.size = 0;
}
