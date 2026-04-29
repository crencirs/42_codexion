/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util_mtxm.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 10:30:52 by sukang            #+#    #+#             */
/*   Updated: 2026/04/08 00:28:18 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "util_mtxm.h"
#include "util_pt_mtx.h"

int	mtxm_init(t_mtxm *pmtxm, int def)
{
	int	ret;

	ret = pt_mtx_init(&pmtxm->smtx);
	if (0 != ret)
		return (ret);
	pmtxm->i = def;
	return (0);
}

int	mtxm_destroy(t_mtxm *pmtxm)
{
	int	ret;

	ret = pt_mtx_destroy(&pmtxm->smtx);
	if (0 != ret)
		return (ret);
	return (0);
}

int	mtxm_get(t_mtxm *pmtxm)
{
	int	value;

	pt_mtx_lock(&pmtxm->smtx);
	value = pmtxm->i;
	pt_mtx_unlock(&pmtxm->smtx);
	return (value);
}

int	mtxm_set(t_mtxm *pmtxm, int value)
{
	pt_mtx_lock(&pmtxm->smtx);
	pmtxm->i = value;
	pt_mtx_unlock(&pmtxm->smtx);
	return (0);
}

int	mtxm_adj(t_mtxm *pmtxm, int amount)
{
	pt_mtx_lock(&pmtxm->smtx);
	pmtxm->i = pmtxm->i + amount;
	pt_mtx_unlock(&pmtxm->smtx);
	return (0);
}
