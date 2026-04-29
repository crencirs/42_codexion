/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap_compare.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 10:41:47 by sukang            #+#    #+#             */
/*   Updated: 2026/04/01 10:16:37 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "heap_compare.h"
#include "cdx_types.h"

int	func_comp_key(void *key1, void *key2)
{
	struct timeval	*tv1;
	struct timeval	*tv2;

	tv1 = (struct timeval *)key1;
	tv2 = (struct timeval *)key2;
	if (tv1->tv_sec > tv2->tv_sec)
		return (1);
	if (tv1->tv_sec < tv2->tv_sec)
		return (-1);
	if (tv1->tv_usec > tv2->tv_usec)
		return (1);
	if (tv1->tv_usec < tv2->tv_usec)
		return (-1);
	return (0);
}

int	func_comp_content(void *content1, void *content2)
{
	t_coder	*pcoder1;
	t_coder	*pcoder2;

	pcoder1 = (t_coder *)content1;
	pcoder2 = (t_coder *)content2;
	if (pcoder1->num == pcoder2->num)
		return (0);
	else if (pcoder1->num > pcoder2->num)
		return (1);
	else
		return (-1);
}
