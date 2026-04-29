/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util_print.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 11:59:59 by sukang            #+#    #+#             */
/*   Updated: 2026/04/02 10:25:57 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTIL_PRINT_H
# define UTIL_PRINT_H

# include <stdio.h>
# include "cdx_types.h"

int	print(t_cdx *pcdx, FILE *file, char *msg);
int	print_i(t_cdx *pcdx, char *fmt, int d);
int	print_i2(t_cdx *pcdx, char *fmt, int d, int d2);
int	print_c(t_cdx *pcdx, char *fmt, int d);
int	print_c2(t_cdx *pcdx, char *fmt, int d, int d2);

#endif
