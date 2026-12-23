/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_helpers.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eabdulla <eabdulla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 14:46:00 by jaboulka          #+#    #+#             */
/*   Updated: 2026/12/23 14:55:02 by eabdulla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

int	atoi_ps(char *str, long *res)
{
	int		i;
	int		sign;

	i = 0;
	sign = 1;
	*res = 0;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = -sign;
		i++;
	}
	if (!(str[i] >= '0' && str[i] <= '9'))
		return (0);
	while (str[i] >= '0' && str[i] <= '9')
	{
		*res = *res * 10 + (str[i++] - '0');
		if ((*res * sign < INT_MIN || *res * sign > INT_MAX))
			return (0);
	}
	if (str[i])
		return (0);
	*res = *res * sign;
	return (1);
}

int	check_dup(t_list *header)
{
	t_list	*outer_header;

	outer_header = header;
	while (outer_header)
	{
		header = outer_header->next;
		while (header)
		{
			if (outer_header->content == header->content)
				return (0);
			header = header->next;
		}
		outer_header = outer_header->next;
	}
	return (1);
}

int	check_flags(char *str, t_all *pswap)
{
	if (strcmp_ps("--simple", str) == 1)
		pswap->levels = SIMPLE;
	else if (strcmp_ps("--medium", str) == 1)
		pswap->levels = MEDIUM;
	else if (strcmp_ps("--complex", str) == 1)
		pswap->levels = COMPLEX;
	else if (strcmp_ps("--adaptive", str) == 1)
		pswap->levels = ADAPTIVE;
	else if (strcmp_ps("--bench", str) == 1)
		pswap->bench = 1;
	else
		return (0);
	return (1);
}

void	call_flags(t_all *pswap)
{
	if (pswap->levels == ADAPTIVE)
		adaptive_ps(pswap);
	else if (pswap->levels == SIMPLE)
		sort_simple(pswap);
	else if (pswap->levels == MEDIUM)
		sort_medium(pswap);
	else if (pswap->levels == COMPLEX)
		sort_complex(pswap);
}
