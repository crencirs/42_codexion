/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor_burnout.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/01 12:08:13 by sukang            #+#    #+#             */
/*   Updated: 2026/04/09 10:16:16 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "monitor_burnout.h"
#include "cdx_utils.h"
#include "burn_out.h"

static int	_for_do_mon(int i, void *arg)
{
	t_cdx	*pcdx;

	pcdx = (t_cdx *)arg;
	if (is_burn_out(&pcdx->coders[i]))
	{
		print_state(pcdx, PRINT_STATE_BURNED_OUT, pcdx->coders[i].num);
		mtxm_set(&pcdx->mtxm_exit, 1);
		return (1);
	}
	return (0);
}

static int	_is_all_state_end(int i, void *arg)
{
	t_cdx	*pcdx;

	pcdx = (t_cdx *)arg;
	if (CODER_STATE_END != mtxm_get(&pcdx->coders[i].mtxm_state))
		return (1);
	return (0);
}

static void	*_monitor(void *arg)
{
	t_cdx	*pcdx;

	pcdx = (t_cdx *)arg;
	while (1)
	{
		if (0 != ft_for(0, pcdx->coder_n, _for_do_mon, pcdx))
			break ;
		else if (0 == ft_for(0, pcdx->coder_n, _is_all_state_end, pcdx))
			break ;
		usleep(1000);
	}
	return (NULL);
}

int	monitor_burnout(t_cdx *pcdx)
{
	int	ret;

	pcdx->spt_mon.start_routine = _monitor;
	pcdx->spt_mon.arg = pcdx;
	ret = pt_create(&pcdx->spt_mon);
	if (0 != ret)
		return (ret);
	return (0);
}

int	unmonitor_burnout(t_cdx *pcdx)
{
	int	ret;

	ret = pt_join(&pcdx->spt_mon);
	if (0 != ret)
		return (ret);
	return (0);
}
