/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util_pt_mtx.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 10:29:23 by sukang            #+#    #+#             */
/*   Updated: 2026/04/07 23:50:16 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>
#include "util_pt_mtx.h"

int	pt_mtx_init(t_smtx *psmtx)
{
	int	ret;

	if (! psmtx->is_active)
	{
		ret = pthread_mutex_init(&psmtx->mtx, &psmtx->attr);
		if (0 != ret)
		{
			fprintf(stderr, "failed to pthread_mutex_init\n");
			return (ret);
		}
		psmtx->is_active = 1;
	}
	return (0);
}

int	pt_mtx_destroy(t_smtx *psmtx)
{
	int	ret;

	if (psmtx->is_active)
	{
		ret = pthread_mutex_destroy(&psmtx->mtx);
		if (0 != ret)
		{
			fprintf(stderr, "failed to pthread_mutex_destroy\n");
			return (ret);
		}
		psmtx->is_active = 0;
	}
	return (0);
}

int	pt_mtx_lock(t_smtx *psmtx)
{
	int	ret;

	if (psmtx->is_active)
	{
		ret = pthread_mutex_lock(&psmtx->mtx);
		if (0 != ret)
		{
			fprintf(stderr, "failed to pthread_mutex_lock\n");
			return (ret);
		}
	}
	return (0);
}

int	pt_mtx_unlock(t_smtx *psmtx)
{
	int	ret;

	if (psmtx->is_active)
	{
		ret = pthread_mutex_unlock(&psmtx->mtx);
		if (0 != ret)
		{
			fprintf(stderr, "failed to pthread_mutex_unlock");
			return (ret);
		}
	}
	return (0);
}
