/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 14:02:39 by sukang            #+#    #+#             */
/*   Updated: 2026/04/09 10:16:44 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cdx_utils.h"
#include "check_args.h"
#include "prepare_usbs.h"
#include "do_work.h"
#include "monitor_burnout.h"
#include "leave_work.h"
#include "return_usbs.h"

static void	_clear_cdx(t_cdx *pcdx)
{
	unmonitor_burnout(pcdx);
	leave_work(pcdx);
	return_usb(pcdx);
	mtxm_destroy(&pcdx->mtxm_exit);
	pt_mtx_destroy(&pcdx->smtx_print);
	pt_mtx_destroy(&pcdx->smtx_heap);
}

int	main(int argc, char *argv[])
{
	t_cdx	cdx;

	if (0 != check_args(argc, argv, &cdx))
		return (1);
	if (0 != gettimeofday(&cdx.tv_start, NULL))
		fprintf(stderr, "failed to gettimeofday\n");
	else
	{
		if (0 != prepare_usbs(&cdx) || 0 != do_work(&cdx)
			|| 0 != monitor_burnout(&cdx) || 0 != unmonitor_burnout(&cdx)
			|| 0 != leave_work(&cdx) || 0 != return_usb(&cdx))
			(void)0;
	}
	_clear_cdx(&cdx);
	return (0);
}
