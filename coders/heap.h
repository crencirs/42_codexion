/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/25 13:53:56 by sukang            #+#    #+#             */
/*   Updated: 2026/03/30 00:51:13 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef HEAP_H
# define HEAP_H

typedef int	(*t_func_comp)(void *key1, void *key2);

typedef struct s_heap_element
{
	void	*key;
	void	*content;
}	t_heap_element;

typedef struct s_heap
{
	t_heap_element	*tree;
	int				size;
	int				max_size;
	t_func_comp		func_comp_key;
	t_func_comp		func_comp_content;
}	t_heap;

t_heap			*heap_create(int size,
					t_func_comp func_comp_key, t_func_comp func_comp_content);
void			heap_destory(t_heap **pheap);
void			heap_insert(t_heap *pheap, void *key, void *content);
t_heap_element	heap_root_delete(t_heap *pheap);
t_heap_element	heap_content_delete(t_heap *pheap, void *content);
int				heap_has_key(t_heap *pheap, void *key);
int				heap_has_content(t_heap *pheap, void *content);
void			*heap_get_top_content(t_heap *pheap);

#endif
