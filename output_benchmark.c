/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   output_benchmark.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youdih <youdih@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 21:34:05 by youdih            #+#    #+#             */
/*   Updated: 2026/11/30 19:44:02 by youdih           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	output_number(int number)
{
	if (number < 10)
		write(2, "0", 1);
	ft_putnbr_fd(number, 2);
}

static void	output_disorder(t_state *state)
{
	int	int_part;
	int	fra_part;

	int_part = state->disorder;
	fra_part = (state->disorder - int_part) * 100;
	output_number(int_part);
	write(2, ".", 1);
	output_number(fra_part);
	write(2, "%\n", 2);
}

static void	output_strategy(t_state *state)
{
	char	*strats[5];

	strats[1] = "Adaptive";
	strats[2] = "Simple";
	strats[3] = "Medium";
	strats[4] = "Complex";
	ft_putstr_fd("[bench] strategy:  ", 2);
	ft_putstr_fd(strats[state->strategy], 2);
	if (state->strategy == SIMPLE || (state->strategy == ADAPTIVE && state->disorder < 20))
		write(2, " / O(n²)", 9);
	else if (state->strategy == MEDIUM || (state->strategy == ADAPTIVE && state->disorder < 50))
		write(2, " / O(n√n)", 11);
	else
		write(2, " / O(n log n)", 13);
	write(2, "\n", 1);
}

static void	output_total_ops(t_state *state)
{
	ft_putstr_fd("\n[bench] sa:  ", 2);
	ft_putnbr_fd(state->operations[SA], 2);
	ft_putstr_fd("  sb:  ", 2);
	ft_putnbr_fd(state->operations[SB], 2);
	ft_putstr_fd("  ss:  ", 2);
	ft_putnbr_fd(state->operations[SS], 2);
	ft_putstr_fd("  pa:  ", 2);
	ft_putnbr_fd(state->operations[PA], 2);
	ft_putstr_fd("  pb:  ", 2);
	ft_putnbr_fd(state->operations[PB], 2);
	ft_putstr_fd("\n[bench] ra:  ", 2);
	ft_putnbr_fd(state->operations[RA], 2);
	ft_putstr_fd("  rb:  ", 2);
	ft_putnbr_fd(state->operations[RB], 2);
	ft_putstr_fd("  rr:  ", 2);
	ft_putnbr_fd(state->operations[RR], 2);
	ft_putstr_fd("  rra:  ", 2);
	ft_putnbr_fd(state->operations[RRA], 2);
	ft_putstr_fd("  rrb:  ", 2);
	ft_putnbr_fd(state->operations[RRB], 2);
	ft_putstr_fd("  rrr:  ", 2);
	ft_putnbr_fd(state->operations[RRR], 2);
}

void	output_benchmark(t_state *state)
{
	int	i;
	int	total;

	ft_putstr_fd("[bench] disorder:  ", 2);
	output_disorder(state);
	output_strategy(state);
	ft_putstr_fd("[bench] total_ops:  ", 2);
	i = 0;
	total = 0;
	while (i < 11)
		total += state->operations[i++];
	ft_putnbr_fd(total, 2);
	output_total_ops(state);
	write(2, "\n", 1);
}
