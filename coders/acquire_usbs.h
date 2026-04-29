/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   acquire_usbs.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 10:28:45 by sukang            #+#    #+#             */
/*   Updated: 2026/04/02 10:28:45 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ACQUIRE_USBS_H
# define ACQUIRE_USBS_H

# include "cdx_types.h"

t_usb	*get_usb_first(t_coder *pcoder);
t_usb	*get_usb_second(t_coder *pcoder);

#endif
