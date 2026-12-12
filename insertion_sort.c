/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   insertion_sort.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtraore <dtraore@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 09:20:51 by dtraore           #+#    #+#             */
/*   Updated: 2026/12/12 09:54:08 by dtraore          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>

void	insertion_sort(int *a, int size)
{
	int	i;
	int	j;
	int	key;

	if (size <= 1)
		return ;
	i = 1;
	while (i < size)
	{
		key = a[i];
		j = i - 1;
		while (j >= 0 && a[j] > key)
		{
			a[j + 1] = a[j];
			j--;
		}
		a[j + 1] = key;
		i++;
	}
	return ;
}

int	main(void)
{
	int	flag = 1;
	int	arr[] = {100,54,98,4,88,8,3,76,2,4,3,0,8,9,6,6,5,1,8,5};
	insertion_sort(arr, 20);
	printf("%d ", arr[0]);
	for (int i = 0; i < 19; i++)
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
