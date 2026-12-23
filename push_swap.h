/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jaboulka <jaboulka@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 14:51:08 by jaboulka          #+#    #+#             */
/*   Updated: 2026/12/23 18:47:59 by jaboulka         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <unistd.h>
# include <limits.h>
# include <stdlib.h>

typedef struct s_list
{
	int				content;
	int				index;
	struct s_list	*next;
	struct s_list	*prev;
}	t_list;

typedef struct s_op
{
	int	sa;
	int	sb;
	int	ss;
	int	pa;
	int	pb;
	int	ra;
	int	rb;
	int	rr;
	int	rra;
	int	rrb;
	int	rrr;
}	t_op;

typedef struct s_stack
{
	t_list	*head;
	t_list	*tail;
	int		size;
}	t_stack;

typedef enum s_strategy
{
	SIMPLE,
	MEDIUM,
	COMPLEX,
	ADAPTIVE
}	t_strategy;

typedef struct s_all
{
	t_stack		a;
	t_stack		b;
	t_op		op;
	t_strategy	levels;
	double		disorder;
	int			bench;
	int			no_print;
}	t_all;

/*parsing*/

int		main_helper_ps(char **av, t_all *pswap);

void	all_init(t_all *pswap);
int		parsing_ps(char **av, int *i, t_all *pswap);
int		check_dup(t_list *header);
int		atoi_ps(char *str, long *res);
int		check_flags(char *str, t_all *pswap);
void	call_flags(t_all *pswap);
void	freeyer_ps(t_all *pswap);

/*libft tweaked functions*/

t_list	*lstnew_ps(int content);
void	lstadd_back_ps(t_all *pswap, t_list *new);
t_list	*lstlast_ps(t_list *lst);

int		strcmp_ps(char *s1, char *s2);
int		strlen_ps(char *str);

char	*substr_ps(char *s, unsigned int start, size_t len);
void	*calloc_ps(size_t nmemb, size_t size);
char	**split_ps(char *s, char c);

/*strategies*/

int		is_sorted(t_stack *a);
void	sort_three(t_all *pswap);
int		small_sort(t_all *pswap);
void	disorder_ps(t_all *pswap);

int		find_position(t_stack *s, int target_index);
void	assign_index(t_stack *a);
void	bring_to_top(t_all *pswap, int pos);
void	bring_to_top_b(t_all *pswap, int pos);

void	sort_simple(t_all *pswap);
void	sort_medium(t_all *pswap);
void	sort_complex(t_all *pswap);
void	adaptive_ps(t_all *pswap);

/*operations*/

void	sa(t_all *pswap);
void	sb(t_all *pswap);
void	ss(t_all *pswap);

void	pa(t_all *pswap);
void	pb(t_all *pswap);

void	rra(t_all *pswap);
void	rrb(t_all *pswap);
void	rrr(t_all *pswap);

void	ra(t_all *pswap);
void	rb(t_all *pswap);
void	rr(t_all *pswap);

/*bench*/

void	bench_ps(t_all *pswap);
void	putstr_err(char *s);
void	putnbr_err(int n);

#endif
