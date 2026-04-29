/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   prepare_usbs.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 13:34:19 by sukang            #+#    #+#             */
/*   Updated: 2026/04/09 00:06:17 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "prepare_usbs.h"
#include "cdx_utils.h"
#include "heap.h"
#include "heap_compare.h"

static int	_for_prepare_usbs(int i, void *arg)
{
	t_cdx	*pcdx;

	pcdx = (t_cdx *)arg;
	pcdx->usbs[i].pcdx = pcdx;
	pcdx->usbs[i].num = i + 1;
	pt_mtx_init(&pcdx->usbs[i].smtx);
	pcdx->usbs[i].heap = heap_create(2, func_comp_key, func_comp_content);
	if (! pcdx->usbs[i].heap)
	{
		fprintf(stderr, "failed to heap_create\n");
		return (1);
	}
	return (0);
}

int	prepare_usbs(t_cdx *pcdx)
{
	pcdx->usbs = ft_calloc(pcdx->coder_n, sizeof(t_usb));
	if (NULL == pcdx->usbs)
	{
		fprintf(stderr, "failed to ft_calloc in prepare_usbs\n");
		return (1);
	}
	return (ft_for(0, pcdx->coder_n, _for_prepare_usbs, pcdx));
}
