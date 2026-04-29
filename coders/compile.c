/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   compile.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 13:14:20 by sukang            #+#    #+#             */
/*   Updated: 2026/04/08 02:18:12 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "compile.h"
#include "cdx_utils.h"
#include "acquire_usbs.h"

void	_print_heap_usb(t_cdx *pcdx, int d, t_usb *usb);
int		_insert_heap(t_coder *pcoder, t_usb *usbs[2]);
void	_get_heap_top(t_coder *pcoder, t_compile_arg *arg);
void	_update_last_tv(t_coder *pcoder);

static int	_is_cooldown(t_coder *pcoder, t_compile_arg *arg)
{
	pt_mtx_lock(&arg->usbs[0]->smtx);
	if (mtxm_get(&pcoder->pcdx->mtxm_exit))
		return (pt_mtx_unlock(&arg->usbs[0]->smtx), -1);
	if (!(pcoder->pcdx->cod_ms < get_time_diff_ms(arg->usbs[0]->last_tv, NULL)))
	{
		pt_mtx_unlock(&arg->usbs[0]->smtx);
		usleep(1);
		return (1);
	}
	pt_mtx_unlock(&arg->usbs[0]->smtx);
	pt_mtx_lock(&arg->usbs[1]->smtx);
	if (mtxm_get(&pcoder->pcdx->mtxm_exit))
		return (pt_mtx_unlock(&arg->usbs[1]->smtx), -1);
	if (!(pcoder->pcdx->cod_ms < get_time_diff_ms(arg->usbs[1]->last_tv, NULL)))
	{
		pt_mtx_unlock(&arg->usbs[1]->smtx);
		usleep(1);
		return (1);
	}
	pt_mtx_unlock(&arg->usbs[1]->smtx);
	return (0);
}

static int	_do_compile_1(t_coder *pcoder, t_compile_arg *arg)
{
	pt_mtx_lock(&arg->usbs[0]->smtx);
	pt_mtx_lock(&arg->usbs[1]->smtx);
	if (mtxm_get(&pcoder->pcdx->mtxm_exit))
	{
		pt_mtx_unlock(&arg->usbs[0]->smtx);
		pt_mtx_unlock(&arg->usbs[1]->smtx);
		return (-1);
	}
	print_state(pcoder->pcdx, PRINT_STATE_TAKEN_USB, pcoder->num);
	print_state(pcoder->pcdx, PRINT_STATE_TAKEN_USB, pcoder->num);
	pt_mtx_lock(&pcoder->pcdx->smtx_heap);
	heap_content_delete(arg->usbs[0]->heap, pcoder);
	heap_content_delete(arg->usbs[1]->heap, pcoder);
	pt_mtx_unlock(&pcoder->pcdx->smtx_heap);
	print_state(pcoder->pcdx, PRINT_STATE_COMPILING_S, pcoder->num);
	_update_last_tv(pcoder);
	gettimeofday(&arg->now, NULL);
	while (pcoder->pcdx->com_ms > get_time_diff_ms(arg->now, NULL)
		&& ! mtxm_get(&pcoder->pcdx->mtxm_exit))
		usleep(1000);
	return (0);
}

static int	_do_compile_2(t_coder *pcoder, t_compile_arg *arg)
{
	if (mtxm_get(&pcoder->pcdx->mtxm_exit))
	{
		pt_mtx_unlock(&arg->usbs[0]->smtx);
		pt_mtx_unlock(&arg->usbs[1]->smtx);
		return (-1);
	}
	mtxm_adj(&pcoder->mtxm_com_cnt, 1);
	print_state(pcoder->pcdx, PRINT_STATE_COMPILING_E, pcoder->num);
	gettimeofday(&arg->usbs[0]->last_tv, NULL);
	arg->usbs[1]->last_tv = arg->usbs[0]->last_tv;
	mtxm_set(&pcoder->mtxm_state, CODER_STATE_DBG);
	arg->is_compiled = 1;
	pt_mtx_unlock(&arg->usbs[1]->smtx);
	pt_mtx_unlock(&arg->usbs[0]->smtx);
	return (0);
}

static int	_prepare_compile_arg(t_coder *pcoder, t_compile_arg *arg)
{
	arg->usbs[0] = get_usb_first(pcoder);
	arg->usbs[1] = get_usb_second(pcoder);
	if (1 == pcoder->pcdx->coder_n || 0 > _insert_heap(pcoder, arg->usbs))
		return (-1);
	arg->is_compiled = 0;
	arg->func_compiles[0] = _is_cooldown;
	arg->func_compiles[1] = _do_compile_1;
	arg->func_compiles[2] = _do_compile_2;
	return (0);
}

int	compile(t_coder *pcoder)
{
	t_compile_arg	arg;

	if (0 > _prepare_compile_arg(pcoder, &arg))
		return (-1);
	while (! mtxm_get(&pcoder->pcdx->mtxm_exit) && ! arg.is_compiled)
	{
		_get_heap_top(pcoder, &arg);
		if (arg.tc_0->num == pcoder->num && arg.tc_1->num == pcoder->num)
		{
			arg.while_i = 0;
			while (arg.while_i < 3)
			{
				arg.ret = arg.func_compiles[arg.while_i++](pcoder, &arg);
				if (0 > arg.ret)
					return (-1);
				else if (arg.ret)
					break ;
			}
		}
		if (! arg.is_compiled)
			usleep(1000);
	}
	return (0);
}
