/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util_mem.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 22:06:18 by sukang            #+#    #+#             */
/*   Updated: 2026/04/01 10:08:56 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "util_mem.h"

void	*ft_calloc(size_t nmemb, size_t size)
{
	void	*ptr;
	size_t	total;
	size_t	pos;

	total = nmemb * size;
	if (nmemb > 0 && total / nmemb != size)
		return (NULL);
	ptr = malloc(total);
	if (ptr)
	{
		pos = 0;
		while (pos < (total))
		{
			((char *)ptr)[pos] = '\0';
			pos++;
		}
	}
	return (ptr);
}
