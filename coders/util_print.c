/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util_print.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 12:00:31 by sukang            #+#    #+#             */
/*   Updated: 2026/04/07 23:46:20 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "util_print.h"
#include "util_time.h"

int	print(t_cdx *pcdx, FILE *file, char *msg)
{
	int	ret;

	pt_mtx_lock(&pcdx->smtx_print);
	ret = fprintf(file, "%s", msg);
	pt_mtx_unlock(&pcdx->smtx_print);
	return (ret);
}

int	print_i(t_cdx *pcdx, char *fmt, int d)
{
	FILE	*file;
	int		ret;

	file = stdout;
	pt_mtx_lock(&pcdx->smtx_print);
	ret = fprintf(file, fmt, d);
	pt_mtx_unlock(&pcdx->smtx_print);
	return (ret);
}

int	print_i2(t_cdx *pcdx, char *fmt, int d, int d2)
{
	FILE	*file;
	int		ret;

	file = stdout;
	pt_mtx_lock(&pcdx->smtx_print);
	ret = fprintf(file, fmt, d, d2);
	pt_mtx_unlock(&pcdx->smtx_print);
	return (ret);
}

int	print_c(t_cdx *pcdx, char *fmt, int d)
{
	FILE	*file;
	int		ret;
	int		i;

	file = stdout;
	pt_mtx_lock(&pcdx->smtx_print);
	fprintf(file, "%06d | ", (int)get_time_diff_ms(pcdx->tv_start, NULL));
	i = 0;
	while (i++ < d - 1)
	{
		fprintf(file, "                  ");
	}
	ret = fprintf(file, fmt, d);
	pt_mtx_unlock(&pcdx->smtx_print);
	return (ret);
}

int	print_c2(t_cdx *pcdx, char *fmt, int d, int d2)
{
	FILE	*file;
	int		ret;
	int		i;

	file = stdout;
	pt_mtx_lock(&pcdx->smtx_print);
	fprintf(file, "%06d | ", (int)get_time_diff_ms(pcdx->tv_start, NULL));
	i = 0;
	while (i++ < d - 1)
	{
		fprintf(file, CODER_SPACE);
	}
	ret = fprintf(file, fmt, d, d2);
	pt_mtx_unlock(&pcdx->smtx_print);
	return (ret);
}
