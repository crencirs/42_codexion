/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util_pt.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 10:29:23 by sukang            #+#    #+#             */
/*   Updated: 2026/04/09 10:01:39 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include "util_pt.h"

int	pt_create(t_spt *pspt)
{
	int	ret;

	if (! pspt->is_active)
	{
		ret = pthread_create(&pspt->thr, &pspt->attr,
				pspt->start_routine, pspt->arg);
		if (0 != ret)
		{
			fprintf(stderr, "failed to pthread_create\n");
			return (ret);
		}
		pspt->is_active = 1;
	}
	return (0);
}

int	pt_join(t_spt *pspt)
{
	int	ret;

	if (pspt->is_active)
	{
		ret = pthread_join(pspt->thr, &pspt->retval);
		if (0 != ret)
		{
			fprintf(stderr, "failed to pthread_join\n");
			return (ret);
		}
		pspt->is_active = 0;
	}
	return (0);
}
