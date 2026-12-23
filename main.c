/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eabdulla <eabdulla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 11:19:16 by jaboulka          #+#    #+#             */
/*   Updated: 2026/12/23 23:24:17 by eabdulla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int ac, char **av)
{
	t_all	pswap;

	if (ac <= 1)
		return (0);
	all_init(&pswap);
	if (!main_helper_ps(av, &pswap))
	{
		write(2, "Error\n", 6);
		freeyer_ps(&pswap);
		return (1);
	}
	freeyer_ps(&pswap);
	return (0);
}
