/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_ps.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaboulka <jaboulka@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 10:42:05 by jaboulka          #+#    #+#             */
/*   Updated: 2026/12/18 16:15:15 by jaboulka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	disorder_in_percent(t_all *pswap)
{
	int	temp;

	temp = (int)(pswap->disorder * 10000 + 0.5);
	putstr_err("[bench] disorder:  ");
	putnbr_err(temp / 100);
	putstr_err(".");
	if (temp % 100 < 10)
		putstr_err("0");
	putnbr_err(temp % 100);
	putstr_err("%");
}

static void	operations_print(t_all *pswap, int totale)
{
	putstr_err("\n[bench] total_ops: ");
	putnbr_err(totale);
	putstr_err("\n[bench] sa:  ");
	putnbr_err(pswap->op.sa);
	putstr_err("  sb:  ");
	putnbr_err(pswap->op.sb);
	putstr_err("  ss:  ");
	putnbr_err(pswap->op.ss);
	putstr_err("  pa:  ");
	putnbr_err(pswap->op.pa);
	putstr_err("  pb:  ");
	putnbr_err(pswap->op.pb);
	putstr_err("\n[bench] ra:  ");
	putnbr_err(pswap->op.ra);
	putstr_err("  rb:  ");
	putnbr_err(pswap->op.rb);
	putstr_err("  rr:  ");
	putnbr_err(pswap->op.rr);
	putstr_err("  rra: ");
	putnbr_err(pswap->op.rra);
	putstr_err("  rrb: ");
	putnbr_err(pswap->op.rrb);
	putstr_err("  rrr: ");
	putnbr_err(pswap->op.rrr);
}

void	bench_ps(t_all *pswap)
{
	int	totale;

	disorder_in_percent(pswap);
	putstr_err("\n[bench] strategy:  ");
	if (pswap->levels == ADAPTIVE)
	{
		putstr_err("Adaptive / ");
		if (pswap->disorder < 0.2)
			putstr_err("O(n^2)");
		else if (pswap->disorder < 0.5)
			putstr_err("O(n\xE2\x88\x9An)");
		else
			putstr_err("O(n log n)");
	}
	else if (pswap->levels == SIMPLE)
		putstr_err("Simple / O(n^2)");
	else if (pswap->levels == MEDIUM)
		putstr_err("Medium / O(n\xE2\x88\x9An)");
	else
		putstr_err("Complex / O(n log n)");
	totale = pswap->op.sa + pswap->op.sb + pswap->op.ss + pswap->op.pa
		+ pswap->op.pb + pswap->op.ra + pswap->op.rb + pswap->op.rr
		+ pswap->op.rra + pswap->op.rrb + pswap->op.rrr;
	operations_print(pswap, totale);
	write(2, "\n", 1);
}
