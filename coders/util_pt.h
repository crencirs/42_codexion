/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util_pt.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/01 00:10:01 by sukang            #+#    #+#             */
/*   Updated: 2026/04/09 10:00:29 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTIL_PT_H
# define UTIL_PT_H

# include <pthread.h>

typedef struct s_spt
{
	pthread_t			thr;
	pthread_attr_t		attr;
	void				*(*start_routine)(void *arg);
	void				*arg;
	void				*retval;
	int					is_active;
}	t_spt;

int	pt_create(t_spt *pspt);
int	pt_join(t_spt *pspt);

#endif
