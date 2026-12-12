/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   radix_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dtraore <dtraore@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 15:05:27 by dtraore           #+#    #+#             */
/*   Updated: 2026/12/11 15:44:01 by dtraore          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

unsigned int digit(int x, int shift)
{
	unsigned int d;
	d = (unsigned int) x;

	return ((d >> shift) & 0xFFu);
}


int	radix_sort(int *a, int n)
{
	int	*tmp = malloc((size_t)n * sizeof(*tmp));

	if (!tmp)
		return 0;
	for (int shift = 0; shift < 32; shift += 8)
	{
		// we want to organize the LSD byte of a
		// so we use counting sort , with creation of count array and the maximun vakue of the byte is 256 so we considere the minimun value as zeros 
		int	count[256] = {0};
		// count occurrence , the occurence is the current treate byte(digit) 
		for (int i = 0; i < n; i++)
			count[digit(a[i], shift)]++;
		// compute accurate sum of count array
		for (int i = 1; i < 256; i++)
			count[i] += count[i - 1];
		// builts the correcte position on tmp;
		for (int i = n -1; i >= 0; i--)
		{
			tmp[--count[digit(a[i], shift)]] = a[i];
			//count[digit(a[i], shift)]--;
		}
		memcpy(a, tmp, (sizeof(*tmp) * (size_t)n));
	}
	free(tmp);
	return (1);
}

int	main(void)
{
	int	flag = 1;
	int	arr[] = {54,98,4,88,8,3,76,2,4,3,0,8,9,6,6,5,1,8,5};
	radix_sort(arr, 19);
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
