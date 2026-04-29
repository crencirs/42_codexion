/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util_time.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 10:19:24 by sukang            #+#    #+#             */
/*   Updated: 2026/04/06 23:10:32 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTIL_TIME_H
# define UTIL_TIME_H

# include <time.h>
# include <sys/time.h>

struct timespec	get_timeout(long msec);
long long		get_time_diff_us(struct timeval start, struct timeval *pend);
double			get_time_diff_ms(struct timeval start, struct timeval *pend);
struct timeval	get_time_merge_ms(struct timeval tv, double ms);

#endif
