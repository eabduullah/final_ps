/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eabdulla <eabdulla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 18:30:11 by jaboulka          #+#    #+#             */
/*   Updated: 2026/12/23 15:08:12 by eabdulla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	disorder_ps(t_all *pswap)
{
	t_list	*i;
	t_list	*j;
	int		mistakes;
	int		totale_pairs;

	i = pswap->a.head;
	mistakes = 0;
	totale_pairs = 0;
	while (i)
	{
		j = i->next;
		while (j)
		{
			if (i->content > j->content)
				mistakes++;
			totale_pairs++;
			j = j->next;
		}
		i = i->next;
	}
	if (!totale_pairs)
		pswap->disorder = 0;
	else
		pswap->disorder = (double)mistakes / totale_pairs;
}

void	adaptive_ps(t_all *pswap)
{
	disorder_ps(pswap);
	if (pswap->disorder < 0.2)
		sort_simple(pswap);
	else if (pswap->disorder < 0.5)
		sort_medium(pswap);
	else
		sort_complex(pswap);
}
