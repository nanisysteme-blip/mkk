/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtraore <dtraore@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 02:49:46 by dtraore           #+#    #+#             */
/*   Updated: 2026/12/09 09:31:22 by dtraore          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

static	int	apply_a(t_state *state, char *O)
{
	if (!ft_strncmp(O, "pa", 4))
		push_a(state);
	if (!ft_strncmp(O, "pb", 4))
		push_b(state);
	if (!ft_strncmp(O, "sa", 4))
		swap_a(state);
	if (!ft_strncmp(O, "sb", 4))
		swap_b(state);
	if (!ft_strncmp(O, "ss", 4))
		swap_both(state);
	if (!ft_strncmp(O, "ra", 4))
		rotate_a(state);
	else
		return (0);
	return (1);
}

static int	apply_b(t_state *state, char *O)
{
	if (!ft_strncmp(O, "rb", 4))
		rotate_b(state);
	if (!ft_strncmp(O, "rr", 4))
		rotate_both(state);
	if (!ft_strncmp(O, "rra", 4))
		reverse_rotate_a(state);
	if (!ft_strncmp(O, "rrb", 4))
		reverse_rotate_b(state);
	if (!ft_strncmp(O, "rrr", 4))
		reverse_rotate_both(state);
	else
		return (0);
	return (1);
}

int	apply_instruction(t_state *state, char *r_op)
{
	return (apply_a(state, r_op) || apply_b(state, r_op));
}

static int	exec_instruction(t_state *state, char *s)
{
	size_t	len;
	
	len = ft_strlen(s);
	if (len == 0 || s[len - 1] != '\n')
		return (0);
	s[len - 1] = '\0';
	return (apply_instruction(state, s));
}

static int	run_instruction(t_state *state)
{
	char	*r_op;
	int	valide;

	r_op = get_next_line(0);
	valide = 1;
	while (r_op)
	{
		if (!valide || !exec_instruction(state, r_op))
			valide = 0; // pour continuer a lire afin de vider toutes les ligne pour que strash soit null dnas gnl
		free(r_op);
		r_op = get_next_line(0);
	}
	return (valide);
}

int main(int argc, char **argv)
{
	t_state	*state;
	int	sorted;
	int	valide;

	state = initiate_state(argc, argv);
	if (state == NULL)
		exit_error(state);
	printf("------");
	valide = run_instruction(state);
	sorted = is_really_sorted(state);
	if (!valide)
		exit_error(state);
	printf("------");
	full_clean(state);
	if (sorted)
		printf("OK\n");
	else
		printf("KO\n");
	return (0);
}
