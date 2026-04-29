/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util_time.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 10:19:24 by sukang            #+#    #+#             */
/*   Updated: 2026/04/06 23:10:38 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "util_time.h"

struct timespec	get_timeout(long msec)
{
	struct timeval	now;
	struct timespec	ts;
	long long		nsec;

	gettimeofday(&now, NULL);
	ts.tv_sec = now.tv_sec + (msec / 1000);
	nsec = (now.tv_usec + (msec % 1000) * 1000LL) * 1000LL;
	if (nsec >= 1000000000LL)
	{
		ts.tv_sec += 1;
		ts.tv_nsec = nsec - 1000000000LL;
	}
	else
	{
		ts.tv_nsec = nsec;
	}
	return (ts);
}

long long	get_time_diff_us(struct timeval start, struct timeval *pend)
{
	long long	seconds;
	long long	useconds;

	seconds = (long long)pend->tv_sec - (long long)start.tv_sec;
	useconds = (long long)pend->tv_usec - (long long)start.tv_usec;
	return (seconds * 1000000LL + useconds);
}

double	get_time_diff_ms(struct timeval start, struct timeval *pend)
{
	struct timeval	now;
	long long		diff_us;

	if (! pend)
	{
		gettimeofday(&now, NULL);
		pend = &now;
	}
	diff_us = get_time_diff_us(start, pend);
	return ((double)diff_us / 1000.0);
}

struct timeval	get_time_merge_ms(struct timeval tv, double ms)
{
	long	sec_part;
	long	usec_part;

	sec_part = (long)(ms / 1000);
	usec_part = (long)((ms - (double)(sec_part * 1000)) * 1000);
	tv.tv_sec += sec_part;
	tv.tv_usec += usec_part;
	while (tv.tv_usec >= 1000000)
	{
		tv.tv_usec -= 1000000;
		tv.tv_sec++;
	}
	while (tv.tv_usec < 0)
	{
		tv.tv_usec += 1000000;
		tv.tv_sec--;
	}
	return (tv);
}
