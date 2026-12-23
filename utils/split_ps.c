/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_ps.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eabdulla <eabdulla@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 11:29:45 by jaboulka          #+#    #+#             */
/*   Updated: 2026/12/23 23:47:54 by eabdulla         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int	ft_counting(char *s, char c)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	while (s[i] != '\0')
	{
		while (s[i] == c && s[i] != '\0')
			i++;
		if (s[i] != '\0')
			count++;
		while (s[i] != c && s[i] != '\0')
			i++;
	}
	return (count);
}

static char	**ft_freespace(char **ptr, int k)
{
	while (k >= 0)
	{
		free(ptr[k]);
		k--;
	}
	free(ptr);
	return (NULL);
}

static char	**ft_loop(char **array_ptr, char *s, char c, size_t words)
{
	size_t	i;
	size_t	j;
	int		k;

	i = 0;
	k = 0;
	while (words && s[i])
	{
		j = 0;
		while (s[i] == c && s[i] != '\0')
			i++;
		while (s[i] != c && s[i] != '\0')
		{
			i++;
			j++;
		}
		array_ptr[k] = substr_ps(s, i - j, j);
		if (!array_ptr[k])
			return (ft_freespace(array_ptr, k - 1));
		k++;
		words--;
	}
	array_ptr[k] = NULL;
	return (array_ptr);
}

char	**split_ps(char *s, char c)
{
	size_t	words;
	char	**array_ptr;

	if (!s)
		return (NULL);
	words = ft_counting(s, c);
	array_ptr = malloc(sizeof(char *) * (words + 1));
	if (!array_ptr)
		return (NULL);
	return (ft_loop(array_ptr, s, c, words));
}
