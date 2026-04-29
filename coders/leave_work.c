/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   leave_work.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 22:19:51 by sukang            #+#    #+#             */
/*   Updated: 2026/04/09 10:24:49 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "leave_work.h"

static int	_for_leave_work(int i, void *arg)
{
	t_cdx	*pcdx;
	int		ret;

	pcdx = (t_cdx *)arg;
	ret = pt_join(&pcdx->coders[i].spt);
	if (0 != ret)
		return (ret);
	mtxm_destroy(&pcdx->coders[i].mtxm_state);
	mtxm_destroy(&pcdx->coders[i].mtxm_com_cnt);
	pt_mtx_destroy(&pcdx->coders[i].smtx_last_tv);
	return (0);
}

int	leave_work(t_cdx *pcdx)
{
	int	ret;

	ret = 0;
	if (pcdx->coders)
	{
		ret = ft_for(0, pcdx->coder_n, _for_leave_work, pcdx);
		free(pcdx->coders);
		pcdx->coders = NULL;
	}
	return (ret);
}
