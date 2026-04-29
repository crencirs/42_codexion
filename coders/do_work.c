/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   do_work.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 22:19:55 by sukang            #+#    #+#             */
/*   Updated: 2026/04/09 10:08:53 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "do_work.h"
#include "compile.h"
#include "burn_out.h"
#include "cdx_utils.h"

static void	_debugging(t_coder *c)
{
	struct timeval	now;

	print_state(c->pcdx, PRINT_STATE_DEBUGGING_S, c->num);
	gettimeofday(&now, NULL);
	while (c->pcdx->dbg_ms > get_time_diff_ms(now, NULL)
		&& ! mtxm_get(&c->pcdx->mtxm_exit))
	{
		usleep(1000);
	}
	if (mtxm_get(&c->pcdx->mtxm_exit))
		return ;
	print_state(c->pcdx, PRINT_STATE_DEBUGGING_E, c->num);
	mtxm_set(&c->mtxm_state, CODER_STATE_REF);
}

static void	_refactoring(t_coder *c)
{
	struct timeval	now;

	print_state(c->pcdx, PRINT_STATE_REFACTORING_S, c->num);
	gettimeofday(&now, NULL);
	while (c->pcdx->ref_ms > get_time_diff_ms(now, NULL)
		&& ! mtxm_get(&c->pcdx->mtxm_exit))
	{
		usleep(1000);
	}
	if (mtxm_get(&c->pcdx->mtxm_exit))
		return ;
	print_state(c->pcdx, PRINT_STATE_REFACTORING_E, c->num);
	mtxm_set(&c->mtxm_state, CODER_STATE_COM);
}

static int	_exit_or_done(t_coder *c)
{
	if (mtxm_get(&c->pcdx->mtxm_exit))
	{
		mtxm_set(&c->mtxm_state, CODER_STATE_END);
		return (1);
	}
	if (c->pcdx->com_req_n && mtxm_get(&c->mtxm_com_cnt) >= c->pcdx->com_req_n)
	{
		print_state(c->pcdx, PRINT_STATE_ALL_DONE, c->num);
		mtxm_set(&c->mtxm_state, CODER_STATE_END);
		return (1);
	}
	return (0);
}

static void	*_coder_job(void *arg)
{
	t_coder			*c;

	c = (t_coder *)arg;
	print_state(c->pcdx, PRINT_STATE_START, c->num);
	pt_mtx_lock(&c->smtx_last_tv);
	gettimeofday(&c->last_tv, NULL);
	pt_mtx_unlock(&c->smtx_last_tv);
	while (1)
	{
		if (_exit_or_done(c))
			break ;
		if (CODER_STATE_COM == mtxm_get(&c->mtxm_state))
			compile(c);
		else if (CODER_STATE_DBG == mtxm_get(&c->mtxm_state))
			_debugging(c);
		else if (CODER_STATE_REF == mtxm_get(&c->mtxm_state))
			_refactoring(c);
	}
	if (! mtxm_get(&c->pcdx->mtxm_exit))
		print_state(c->pcdx, PRINT_STATE_END, c->num);
	return (NULL);
}

int	do_work(t_cdx *pcdx)
{
	int	i;
	int	ret;

	pcdx->coders = ft_calloc(pcdx->coder_n, sizeof(t_coder));
	if (NULL == pcdx->coders)
		return (fprintf(stderr, "failed to ft_calloc\n"), 1);
	i = 0;
	while (i < pcdx->coder_n)
	{
		pcdx->coders[i].pcdx = pcdx;
		pcdx->coders[i].num = i + 1;
		if (0 != pt_mtx_init(&pcdx->coders[i].smtx_last_tv)
			|| 0 != mtxm_init(&pcdx->coders[i].mtxm_com_cnt, 0)
			|| 0 != mtxm_init(&pcdx->coders[i].mtxm_state, CODER_STATE_COM))
			return (1);
		pcdx->coders[i].spt.start_routine = _coder_job;
		pcdx->coders[i].spt.arg = &pcdx->coders[i];
		ret = pt_create(&pcdx->coders[i].spt);
		if (0 != ret)
			return (ret);
		i++;
	}
	return (0);
}
