/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util_pt_mtx.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/01 00:10:01 by sukang            #+#    #+#             */
/*   Updated: 2026/04/08 02:10:45 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTIL_PT_MTX_H
# define UTIL_PT_MTX_H

# include <pthread.h>

typedef struct s_smtx
{
	pthread_mutex_t		mtx;
	pthread_mutexattr_t	attr;
	int					is_active;
}	t_smtx;

int	pt_mtx_init(t_smtx *psmtx);
int	pt_mtx_destroy(t_smtx *psmtx);
int	pt_mtx_lock(t_smtx *psmtx);
int	pt_mtx_unlock(t_smtx *psmtx);

#endif
