/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   algorithm_complex.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtraore <dtraore@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 03:16:37 by dtraore           #+#    #+#             */
/*   Updated: 2026/12/03 02:20:24 by youdih           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "push_swap.h"

void	apply_complex_algorithm(t_state *state)
{
	int	bit;
	int	count;
	int	n;

	bit = 0;
	while (!is_sorted(state) && ((state->size - 1) >> bit) > 0)
	{
		n = state->size_a;
		count = 0;
		while (count < n)
		{
			if ((state->stack_a->index >> bit) & 1)
				rotate_a(state);
			else
				push_b(state);
			count++;
		}
		while (state->stack_b)
			push_a(state);
		bit++;
	}
}
