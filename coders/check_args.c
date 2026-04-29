/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 22:04:51 by sukang            #+#    #+#             */
/*   Updated: 2026/04/09 00:03:46 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <string.h>
#include "check_args.h"
#include "cdx_utils.h"
#include "print_usage.h"

static int	_check_input_number(t_cdx *pcdx)
{
	if (pcdx->coder_n <= 0)
	{
		fprintf(stderr, "Error: number_of_coders must be numeric "
			"and greater than 0.\n");
		return (1);
	}
	if (pcdx->bur_ms <= 0 || pcdx->com_ms <= 0 || pcdx->dbg_ms <= 0
		|| pcdx->ref_ms <= 0 || pcdx->cod_ms <= 0)
	{
		fprintf(stderr, "Error: Time values must be numeric "
			"and greater than 0.\n");
		return (1);
	}
	if (pcdx->com_req_n <= 0)
	{
		fprintf(stderr, "Error: number_of_compiles_required must be "
			"numeric and greater than 0.\n");
		return (1);
	}
	return (0);
}

static int	_check_input_scheduler(t_cdx *pcdx, char *scheduler)
{
	if (strcmp(scheduler, "fifo") == 0)
		pcdx->scheduler = 0;
	else if (strcmp(scheduler, "edf") == 0)
		pcdx->scheduler = 1;
	else
	{
		fprintf(stderr, "Error: scheduler must be either 'fifo' "
			"or 'edf'.\n");
		return (1);
	}
	return (0);
}

static int	_check_input_use_print_state_ex(t_cdx *pcdx,
	char *use_print_state_ex)
{
	if (strcmp(use_print_state_ex, "0") == 0)
		pcdx->use_print_state_ex = 0;
	else if (strcmp(use_print_state_ex, "1") == 0)
		pcdx->use_print_state_ex = 1;
	else
	{
		fprintf(stderr, "Error: use_print_state_ex must be either '0' "
			"or '1'.\n");
		return (1);
	}
	return (0);
}

int	check_args(int argc, char *argv[], t_cdx *pcdx)
{
	memset(pcdx, 0x00, sizeof(t_cdx));
	if (argc != 9 && argc != 10)
	{
		print_usage(argv[0]);
		return (1);
	}
	pcdx->coder_n = atoi(argv[1]);
	pcdx->bur_ms = atoi(argv[2]);
	pcdx->com_ms = atoi(argv[3]);
	pcdx->dbg_ms = atoi(argv[4]);
	pcdx->ref_ms = atoi(argv[5]);
	pcdx->com_req_n = atoi(argv[6]);
	pcdx->cod_ms = atoi(argv[7]);
	if (0 != _check_input_number(pcdx))
		return (1);
	if (0 != _check_input_scheduler(pcdx, argv[8]))
		return (1);
	if (argc == 10 && 0 != _check_input_use_print_state_ex(pcdx, argv[9]))
		return (1);
	if (0 != pt_mtx_init(&pcdx->smtx_heap))
		return (1);
	if (0 != pt_mtx_init(&pcdx->smtx_print))
		return (1);
	return (mtxm_init(&pcdx->mtxm_exit, 0));
}
