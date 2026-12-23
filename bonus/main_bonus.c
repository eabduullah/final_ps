/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eabdulla <eabdulla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 09:31:27 by eabdulla          #+#    #+#             */
/*   Updated: 2026/12/23 23:47:19 by eabdulla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker.h"

static int	exec_instruction(char *line, t_all *pswap)
{
	if (strcmp_ps(line, "sa") == 1)
		return (sa(pswap), 1);
	if (strcmp_ps(line, "sb") == 1)
		return (sb(pswap), 1);
	if (strcmp_ps(line, "ss") == 1)
		return (ss(pswap), 1);
	if (strcmp_ps(line, "pa") == 1)
		return (pa(pswap), 1);
	if (strcmp_ps(line, "pb") == 1)
		return (pb(pswap), 1);
	if (strcmp_ps(line, "ra") == 1)
		return (ra(pswap), 1);
	if (strcmp_ps(line, "rb") == 1)
		return (rb(pswap), 1);
	if (strcmp_ps(line, "rr") == 1)
		return (rr(pswap), 1);
	if (strcmp_ps(line, "rra") == 1)
		return (rra(pswap), 1);
	if (strcmp_ps(line, "rrb") == 1)
		return (rrb(pswap), 1);
	if (strcmp_ps(line, "rrr") == 1)
		return (rrr(pswap), 1);
	return (0);
}

static void	strip(char *s)
{
	int	i;

	i = 0;
	if (s)
	{
		while (s[i] && s[i] != '\n')
			i++;
		if (s[i] == '\n')
			s[i] = '\0';
	}
}

static int	process(t_all *pswap)
{
	char	*line;

	line = get_next_line(0);
	while (line)
	{
		strip(line);
		if (!exec_instruction(line, pswap))
		{
			free(line);
			get_next_line(-1);
			return (0);
		}
		free(line);
		line = get_next_line(0);
	}
	return (1);
}

int	main(int ac, char **av)
{
	t_all	pswap;

	if (ac < 2)
		return (0);
	all_init(&pswap);
	pswap.no_print = 1;
	if (!main_helper_ps(av, &pswap) || !process(&pswap))
	{
		freeyer_ps(&pswap);
		write(2, "Error\n", 6);
		return (1);
	}
	if (is_sorted(&pswap.a) && pswap.b.size == 0)
		write(1, "OK\n", 3);
	else
		write(1, "KO\n", 3);
	freeyer_ps(&pswap);
	return (0);
}
