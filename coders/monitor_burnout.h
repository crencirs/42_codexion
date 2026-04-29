/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor_burnout.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/01 12:08:15 by sukang            #+#    #+#             */
/*   Updated: 2026/04/01 12:11:38 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MONITOR_BURNOUT_H
# define MONITOR_BURNOUT_H

# include "cdx_types.h"

int	monitor_burnout(t_cdx *pcdx);
int	unmonitor_burnout(t_cdx *pcdx);

#endif