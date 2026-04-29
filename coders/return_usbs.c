/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   return_usbs.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 13:35:20 by sukang            #+#    #+#             */
/*   Updated: 2026/04/09 10:23:48 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cdx_utils.h"

static int	_for_return_usb(int i, void *arg)
{
	t_cdx	*pcdx;

	pcdx = (t_cdx *)arg;
	heap_destory(&pcdx->usbs[i].heap);
	return (pt_mtx_destroy(&pcdx->usbs[i].smtx));
}

int	return_usb(t_cdx *pcdx)
{
	int	ret;

	ret = 0;
	if (pcdx->usbs)
	{
		ret = (ft_for(0, pcdx->coder_n, _for_return_usb, pcdx));
		free(pcdx->usbs);
		pcdx->usbs = NULL;
	}
	return (ret);
}
