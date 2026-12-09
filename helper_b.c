/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   helper_b.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtraore <dtraore@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 01:58:53 by youdih            #+#    #+#             */
/*   Updated: 2026/12/09 09:02:29 by dtraore          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	is_sorted(t_state *state)
{
	t_node	*curr;
	size_t	i;

	i = 0;
	curr = state->stack_a;
	while (i < state->size_a - 1)
	{
		if (curr->index > curr->prev->index) 
			return (0);
		i++;
		curr = curr->prev;
	}
	return (1);
}

int	is_really_sorted(t_state *state)
{
	return ((is_sorted(state) && (state->stack_b == NULL)));
}

static void adaptive_sort(t_state *state)
{
	if (state->disorder < 20)
		apply_simple_algorithm(state);
	else if (state->disorder < 50)
		apply_medium_algorithm(state);
	else
		apply_complex_algorithm(state);
	return ;
}

void	sort(t_state *state)
{
	assign_ranks(state);
	if (is_sorted(state))
		return ;
	if (state->strategy == SIMPLE)
		apply_simple_algorithm(state);
	else if (state->strategy == MEDIUM)
		apply_medium_algorithm(state);
	else if (state->strategy == COMPLEX)
		apply_complex_algorithm(state);
	else
		adaptive_sort(state);
}

int	squareRoot(float n)
{
	float	x;
	float	y;

	x = n;
	y = 1;
	while (x - y)
	{
		x = (x + y) / 2;
		y = n / x;
	}
	return (x);
}

size_t	calculate_distance(t_node *stack, size_t size, size_t target)
{
	size_t	i;
	t_node	*curr;

	i = 0;
	curr = stack;
	while (i < size)
	{
		if (curr->index == target)
			break;
		curr = curr->prev;
		i++;
	}
	return (i);
}
