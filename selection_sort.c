/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   selection_sort.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtraore <dtraore@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 10:38:55 by dtraore           #+#    #+#             */
/*   Updated: 2026/12/12 10:52:42 by dtraore          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>

void	swap(int *a, int *b)
{
	int	c;

	if (!a || !b)
		return ;
	c = *a;
	*a = *b;
	*b = c;
}

void	selection_sort(int *a, int n)
{
	int	i;
	int	index_min;
	int	j;

	if (n <= 1)
		return ;
	i = 0;
	while (i < n - 1)
	{
		j = i + 1;
		index_min = i;
		while (j < n)
		{
			if (a[j] < a[index_min])
				index_min = j;
			j++;
		}
		if (index_min != i)
			swap(&a[i], &a[index_min]);
		i++;
	}
}

int	main(void)
{
	int	flag = 1;
	int	arr[] = {54,98,4,88,8,3,76,2,4,3,0,8,9,6,6,5,1,8,5};
	selection_sort(arr, 19);
	printf("%d ", arr[0]);
	for (int i = 0;i < 18; i++)
	{
		if (arr[i] > arr[i + 1])
			flag = 0;
		printf("%d ", arr[i + 1]);
	}
	if (flag)
		printf("OK\n");
	else
		printf("KO\n");
	return (0);
}

