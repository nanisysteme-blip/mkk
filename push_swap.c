/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youdih <youdih@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 15:35:26 by youdih            #+#    #+#             */
/*   Updated: 2026/12/09 09:01:48 by dtraore          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int argc, char **argv)
{
	t_state	*state;

	state = initiate_state(argc, argv);
	if (!state || state->ret)
		exit_error(state);
	sort(state);
	// TODO handle 3 sized array seperatly.
	// if sorted go bac
	if (state->benchmark)
		output_benchmark(state);
	full_clean(state);
	return (state->ret);
}
