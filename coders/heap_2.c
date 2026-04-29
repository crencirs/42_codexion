/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/25 13:54:10 by sukang            #+#    #+#             */
/*   Updated: 2026/04/02 10:47:15 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heap.h"
#include "cdx_utils.h"

int	heap_has_key(t_heap *pheap, void *key)
{
	int	i;

	i = 1;
	while (i <= pheap->size)
	{
		if (0 == pheap->func_comp_key(key, pheap->tree[i].key))
			return (1);
		i++;
	}
	return (0);
}

int	heap_has_content(t_heap *pheap, void *content)
{
	int	i;

	i = 1;
	while (i <= pheap->size)
	{
		if (0 == pheap->func_comp_content(content, pheap->tree[i].content))
			return (1);
		i++;
	}
	return (0);
}

void	*heap_get_top_content(t_heap *pheap)
{
	if (pheap->size == 0)
		return (NULL);
	return (pheap->tree[1].content);
}
