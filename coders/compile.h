/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   compile.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 10:28:04 by sukang            #+#    #+#             */
/*   Updated: 2026/04/03 02:34:06 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef COMPILE_H
# define COMPILE_H

# include "cdx_types.h"

struct			s_compile_arg;
typedef int		(*t_func_compile)(t_coder *pcoder, struct s_compile_arg *arg);

typedef struct s_compile_arg
{
	t_usb			*usbs[2];
	int				is_compiled;
	t_coder			*tc_0;
	t_coder			*tc_1;
	struct timeval	now;
	int				ret;
	int				while_i;
	t_func_compile	func_compiles[3];
}	t_compile_arg;

int	compile(t_coder *pcoder);

#endif
