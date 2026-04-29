/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   burn_out.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 10:36:30 by sukang            #+#    #+#             */
/*   Updated: 2026/04/08 00:26:49 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "burn_out.h"
#include "cdx_utils.h"

int	is_burn_out(t_coder *pcoder)
{
	t_cdx			*pcdx;

	pcdx = pcoder->pcdx;
	pt_mtx_lock(&pcoder->smtx_last_tv);
	if (pcdx->emp_tv.tv_sec == pcoder->last_tv.tv_sec
		&& pcdx->emp_tv.tv_usec == pcoder->last_tv.tv_usec)
	{
		pt_mtx_unlock(&pcoder->smtx_last_tv);
		return (0);
	}
	pt_mtx_unlock(&pcoder->smtx_last_tv);
	if (pcdx->com_req_n && pcdx->com_req_n == mtxm_get(&pcoder->mtxm_com_cnt))
		return (0);
	pt_mtx_lock(&pcoder->smtx_last_tv);
	if (pcdx->bur_ms < get_time_diff_ms(pcoder->last_tv, NULL))
	{
		pt_mtx_unlock(&pcoder->smtx_last_tv);
		return (1);
	}
	pt_mtx_unlock(&pcoder->smtx_last_tv);
	return (0);
}
