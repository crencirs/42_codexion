/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   compile_inner.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/24 13:14:20 by sukang            #+#    #+#             */
/*   Updated: 2026/04/07 23:42:54 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "compile.h"
#include "cdx_utils.h"
#include "acquire_usbs.h"

void	_print_heap_usb_inner(t_usb *usb)
{
	int		i;
	t_coder	*coder;

	i = 1;
	while (i <= usb->heap->size)
	{
		coder = (t_coder *)usb->heap->tree[i].content;
		if (coder)
		{
			fprintf(stdout, "%d", coder->num);
			if (i < usb->heap->size)
				fprintf(stdout, ",");
		}
		i++;
	}
}

void	_print_heap_usb(t_cdx *pcdx, int d, t_usb *usb)
{
	int		i;
	int		ms;
	int		printed_len;

	if (!pcdx || !usb || !usb->heap || !pcdx->use_print_state_ex)
		return ;
	pt_mtx_lock(&pcdx->smtx_print);
	ms = (int)get_time_diff_ms(pcdx->tv_start, NULL);
	printed_len = fprintf(stdout, "%d", ms);
	i = printed_len;
	if (LEGACY_SPACE_NUM > printed_len)
		while (i++ < LEGACY_SPACE_NUM)
			fprintf(stdout, " ");
	fprintf(stdout, " | %06d : ", ms);
	i = 0;
	while (i++ < d - 1)
		fprintf(stdout, CODER_SPACE);
	fprintf(stdout, "U#%d HEAP[", usb->num);
	_print_heap_usb_inner(usb);
	fprintf(stdout, "]\n");
	pt_mtx_unlock(&pcdx->smtx_print);
}

int	_insert_heap(t_coder *pcoder, t_usb *usbs[2])
{
	pt_mtx_lock(&pcoder->pcdx->smtx_heap);
	if (! heap_has_content(usbs[0]->heap, pcoder))
	{
		gettimeofday(&pcoder->usb_tv[0], NULL);
		if (0 == pcoder->pcdx->scheduler)
			heap_insert(usbs[0]->heap, &pcoder->usb_tv[0], pcoder);
		else
			heap_insert(usbs[0]->heap, &pcoder->last_tv, pcoder);
		_print_heap_usb(pcoder->pcdx, pcoder->num, usbs[0]);
	}
	if (! heap_has_content(usbs[1]->heap, pcoder))
	{
		gettimeofday(&pcoder->usb_tv[1], NULL);
		if (0 == pcoder->pcdx->scheduler)
			heap_insert(usbs[1]->heap, &pcoder->usb_tv[1], pcoder);
		else
			heap_insert(usbs[1]->heap, &pcoder->last_tv, pcoder);
		_print_heap_usb(pcoder->pcdx, pcoder->num, usbs[1]);
	}
	pt_mtx_unlock(&pcoder->pcdx->smtx_heap);
	return (0);
}

void	_get_heap_top(t_coder *pcoder, t_compile_arg *arg)
{
	pt_mtx_lock(&pcoder->pcdx->smtx_heap);
	arg->tc_0 = (t_coder *)heap_get_top_content(arg->usbs[0]->heap);
	arg->tc_1 = (t_coder *)heap_get_top_content(arg->usbs[1]->heap);
	pt_mtx_unlock(&pcoder->pcdx->smtx_heap);
}

void	_update_last_tv(t_coder *pcoder)
{
	pt_mtx_lock(&pcoder->smtx_last_tv);
	gettimeofday(&pcoder->last_tv, NULL);
	pt_mtx_unlock(&pcoder->smtx_last_tv);
}
