/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: youdih <youdih@student.1337.ma>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 00:19:43 by youdih            #+#    #+#             */
/*   Updated: 2026/12/01 03:07:57 by dtraore          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	parse_number(t_state *state, char *arg, size_t arg_len)
{
	size_t	i;
	long	value;
	int	sign;

	i = 0;
	value = 0;
	sign = 1;
	if (arg[i] == '-' || arg[i] == '+')
		if (arg[i++] == '-')
			sign = -1;
	while (i < arg_len)
	{
		if (!ft_isdigit(arg[i]))
			return (0);
		value = value * 10 + (arg[i] - '0');
		if ((value > 2147483648 && sign == -1) || (value > 2147483647 && sign == 1))
			return (0);
		i++;
	}
	value *= sign;
	if(!append_stack(state, value, push_prev))
		state->ret = 1;
	return (1);
}

static int	read_flags(t_state *state, int *flags, char *arg, size_t arg_len)
{
	int	i;

	i = 0;
	while (i < 6)
		flags[i++] = 0;
	flags[5] = state->benchmark;
	if (state->strategy)
		flags[state->strategy] = 1;
	if (arg_len == 10 && ft_strnstr(arg, "--adaptive", arg_len))
		flags[1]++;
	else if (arg_len == 8 && ft_strnstr(arg, "--simple", arg_len))
		flags[2]++;
	else if (arg_len == 8 && ft_strnstr(arg, "--medium", arg_len))
		flags[3]++;
	else if (arg_len == 9 && ft_strnstr(arg, "--complex", arg_len))
		flags[4]++;
	else if (arg_len == 7 && ft_strnstr(arg, "--bench", arg_len))
		flags[5]++;
	else
		return (0);
	return (1);
}

static int	parse_flags(t_state *state, char *arg, size_t arg_len)
{
	int	flags[5];
	int	i;

	if (arg_len < 7)
		return (0);
	if (!read_flags(state, flags, arg, arg_len))
		return (0);
	i = 0;
	while (i < 6 && state->ret == 0)
	{
		if (flags[i] > 1)
			return (0);
		if (i == 5 && flags[i])
			state->benchmark = 1;
		else if (flags[i] && state->strategy && state->strategy != (t_strategy)i)
			return (0);
		else if (flags[i] && !state->strategy)
			state->strategy = (t_strategy)i;
		i++;
	}
	if (!state->benchmark && !state->strategy)
		return (0);
	return (1);
}

t_state	*initiate_state(int argc, char **argv)
{
	int	i;
	t_state	*state;
	size_t	arg_len;
	int	condition;

	condition = 0;
	state = ft_calloc(1, sizeof(t_state));
	if (!state)
		return (NULL);
	i = 1;
	// TODO hanlde the bash thing
	while (i < argc && state->ret == 0)
	{
		arg_len = ft_strlen(argv[i]);
		if (parse_flags(state, argv[i], arg_len))
			condition = 1;
		else if (parse_number(state, argv[i], arg_len))
			condition = 1;
		if (!condition)
			state->ret = 1;
		condition = 0;
		i++;
	}
	if (!state->stack_a)
		exit_error(state);
	update_disorder(state, 1);
	return (state);
}
