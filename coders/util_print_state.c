/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util_print_state.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/06 14:48:54 by sukang            #+#    #+#             */
/*   Updated: 2026/04/08 00:26:49 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "cdx_utils.h"
#include "util_print_state.h"

void	_extend_print_state_inner(t_print_state_arg *arg)
{
	if (arg->print_state == PRINT_STATE_START)
		fprintf(stdout, "C#%d(%2d) START\n", arg->coder_num, arg->com_cnt);
	else if (arg->print_state == PRINT_STATE_TAKEN_USB)
		fprintf(stdout, "C#%d(%2d) USB\n", arg->coder_num, arg->com_cnt);
	else if (arg->print_state == PRINT_STATE_COMPILING_S)
		fprintf(stdout, "C#%d(%2d) COMPILE+\n", arg->coder_num, arg->com_cnt);
	else if (arg->print_state == PRINT_STATE_COMPILING_E)
		fprintf(stdout, "C#%d(%2d) COMPILE-\n", arg->coder_num, arg->com_cnt);
	else if (arg->print_state == PRINT_STATE_DEBUGGING_S)
		fprintf(stdout, "C#%d(%2d) DEBUG+\n", arg->coder_num, arg->com_cnt);
	else if (arg->print_state == PRINT_STATE_DEBUGGING_E)
		fprintf(stdout, "C#%d(%2d) DEBUG-\n", arg->coder_num, arg->com_cnt);
	else if (arg->print_state == PRINT_STATE_REFACTORING_S)
		fprintf(stdout, "C#%d(%2d) REFACT+\n", arg->coder_num, arg->com_cnt);
	else if (arg->print_state == PRINT_STATE_REFACTORING_E)
		fprintf(stdout, "C#%d(%2d) REFACT-\n", arg->coder_num, arg->com_cnt);
	else if (arg->print_state == PRINT_STATE_BURNED_OUT)
		fprintf(stdout, "C#%d(%2d) BURNOUT\n", arg->coder_num, arg->com_cnt);
	else if (arg->print_state == PRINT_STATE_ALL_DONE)
		fprintf(stdout, "C#%d(%2d) ALL DONE\n", arg->coder_num, arg->com_cnt);
	else if (arg->print_state == PRINT_STATE_END)
		fprintf(stdout, "C#%d(%2d) END\n", arg->coder_num, arg->com_cnt);
}

void	_extend_print_state(t_print_state_arg *arg)
{
	int	i;

	i = arg->printed_len;
	if (LEGACY_SPACE_NUM > arg->printed_len)
		while (i++ < LEGACY_SPACE_NUM)
			fprintf(stdout, " ");
	fprintf(stdout, " | %06d : ", arg->ms);
	i = 0;
	while (i++ < arg->coder_num - 1)
		fprintf(stdout, CODER_SPACE);
	_extend_print_state_inner(arg);
}

int	_is_extend_state(enum e_print_state print_state)
{
	if (print_state == PRINT_STATE_START
		|| print_state == PRINT_STATE_COMPILING_E
		|| print_state == PRINT_STATE_DEBUGGING_E
		|| print_state == PRINT_STATE_REFACTORING_E
		|| print_state == PRINT_STATE_ALL_DONE
		|| print_state == PRINT_STATE_END)
		return (1);
	return (0);
}

void	_print_state_inner(t_cdx *pcdx, t_print_state_arg *parg)
{
	if (pcdx->use_print_state_ex && _is_extend_state(parg->print_state))
		parg->printed_len = fprintf(stdout, "%d", parg->ms);
	else if (parg->print_state == PRINT_STATE_TAKEN_USB)
		parg->printed_len = fprintf(stdout, "%d %d has taken a dongle",
				parg->ms, parg->coder_num);
	else if (parg->print_state == PRINT_STATE_COMPILING_S)
		parg->printed_len = fprintf(stdout, "%d %d is compiling",
				parg->ms, parg->coder_num);
	else if (parg->print_state == PRINT_STATE_DEBUGGING_S)
		parg->printed_len = fprintf(stdout, "%d %d is debugging",
				parg->ms, parg->coder_num);
	else if (parg->print_state == PRINT_STATE_REFACTORING_S)
		parg->printed_len = fprintf(stdout, "%d %d is refactoring",
				parg->ms, parg->coder_num);
	else if (parg->print_state == PRINT_STATE_BURNED_OUT)
		parg->printed_len = fprintf(stdout, "%d %d burned out",
				parg->ms, parg->coder_num);
	if (pcdx->use_print_state_ex)
		_extend_print_state(parg);
	else if (! _is_extend_state(parg->print_state))
		fprintf(stdout, "\n");
}

void	print_state(t_cdx *pcdx, enum e_print_state print_state, int coder_num)
{
	t_print_state_arg	arg;

	pt_mtx_lock(&pcdx->smtx_print);
	arg.print_state = print_state;
	arg.coder_num = coder_num;
	arg.ms = (int)get_time_diff_ms(pcdx->tv_start, NULL);
	arg.com_cnt = mtxm_get(&pcdx->coders[coder_num - 1].mtxm_com_cnt);
	_print_state_inner(pcdx, &arg);
	pt_mtx_unlock(&pcdx->smtx_print);
}
