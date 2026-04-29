/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util_mtxm.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/01 00:07:39 by sukang            #+#    #+#             */
/*   Updated: 2026/04/08 00:28:40 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTIL_MTXM_H
# define UTIL_MTXM_H

# include <sys/time.h>
# include "cdx_types.h"

int	mtxm_init(t_mtxm *pmtxm, int def);
int	mtxm_destroy(t_mtxm *pmtxm);
int	mtxm_get(t_mtxm *pmtxm);
int	mtxm_set(t_mtxm *pmtxm, int value);
int	mtxm_adj(t_mtxm *pmtxm, int amount);

#endif
