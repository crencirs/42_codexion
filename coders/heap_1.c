/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_1.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/25 13:54:10 by sukang            #+#    #+#             */
/*   Updated: 2026/04/02 10:47:04 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heap.h"
#include "cdx_utils.h"

t_heap	*heap_create(int size,
			t_func_comp func_comp_key, t_func_comp func_comp_content)
{
	t_heap	*pheap;

	pheap = ft_calloc(1, sizeof(t_heap));
	if (! pheap)
		return (NULL);
	pheap->max_size = size;
	pheap->tree = ft_calloc(size + 1, sizeof(t_heap_element));
	if (! pheap->tree)
	{
		free(pheap);
		return (NULL);
	}
	pheap->func_comp_key = func_comp_key;
	pheap->func_comp_content = func_comp_content;
	return (pheap);
}

void	heap_destory(t_heap **pheap)
{
	if (pheap && *pheap)
	{
		if ((*pheap)->tree)
		{
			free((*pheap)->tree);
			(*pheap)->tree = NULL;
		}
		free(*pheap);
		*pheap = NULL;
	}
}

void	heap_insert(t_heap *pheap, void *key, void *content)
{
	int	i;

	if (! pheap || pheap->size >= pheap->max_size)
		return ;
	pheap->size++;
	i = pheap->size;
	while ((i != 1) && 0 > pheap->func_comp_key(key, pheap->tree[i / 2].key))
	{
		pheap->tree[i] = pheap->tree[i / 2];
		i /= 2;
	}
	pheap->tree[i].key = key;
	pheap->tree[i].content = content;
}

t_heap_element	heap_root_delete(t_heap *pheap)
{
	int				parent;
	int				child;
	t_heap_element	elem;
	t_heap_element	temp;

	elem = pheap->tree[1];
	temp = pheap->tree[pheap->size];
	pheap->size--;
	parent = 1;
	child = 2;
	while (child <= pheap->size)
	{
		if (child < pheap->size && 0 > pheap->func_comp_key(
				pheap->tree[child + 1].key, pheap->tree[child].key))
			child++;
		if (0 >= pheap->func_comp_key(temp.key, pheap->tree[child].key))
			break ;
		pheap->tree[parent] = pheap->tree[child];
		parent = child;
		child *= 2;
	}
	pheap->tree[parent] = temp;
	return (elem);
}

t_heap_element	heap_content_delete(t_heap *pheap, void *content)
{
	int				idx;
	t_heap_element	elem;

	elem.key = NULL;
	elem.content = NULL;
	if (! pheap || pheap->size == 0 || ! heap_has_content(pheap, content))
		return (elem);
	idx = 1;
	while (idx <= pheap->size && 0 != pheap->func_comp_content(
			content, pheap->tree[idx].content))
		idx++;
	if (idx > pheap->size)
		return (elem);
	elem = pheap->tree[idx];
	while (idx > 1)
	{
		pheap->tree[idx] = pheap->tree[idx / 2];
		idx /= 2;
	}
	pheap->tree[1] = elem;
	return (heap_root_delete(pheap));
}
