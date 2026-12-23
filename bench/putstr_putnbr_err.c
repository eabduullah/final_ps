/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   putstr_putnbr_err.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaboulka <jaboulka@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 11:33:32 by jaboulka          #+#    #+#             */
/*   Updated: 2026/12/18 16:15:47 by jaboulka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	putstr_err(char *str)
{
	int	len;

	len = 0;
	while (str[len])
		len++;
	write(2, str, len);
}

void	putnbr_err(int n)
{
	char	c;

	if (n >= 10)
		putnbr_err(n / 10);
	c = '0' + (n % 10);
	write(2, &c, 1);
}
