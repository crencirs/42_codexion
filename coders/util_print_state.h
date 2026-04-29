/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util_print_state.h                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/06 14:48:55 by sukang            #+#    #+#             */
/*   Updated: 2026/04/06 21:23:33 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTIL_PRINT_STATE_H
# define UTIL_PRINT_STATE_H

# include "cdx_types.h"

enum e_print_state
{
	PRINT_STATE_START,
	PRINT_STATE_TAKEN_USB,
	PRINT_STATE_COMPILING_S,
	PRINT_STATE_COMPILING_E,
	PRINT_STATE_DEBUGGING_S,
	PRINT_STATE_DEBUGGING_E,
	PRINT_STATE_REFACTORING_S,
	PRINT_STATE_REFACTORING_E,
	PRINT_STATE_BURNED_OUT,
	PRINT_STATE_ALL_DONE,
	PRINT_STATE_END,
};

typedef struct s_print_state_arg
{
	enum e_print_state	print_state;
	int					coder_num;
	int					ms;
	int					com_cnt;
	int					printed_len;
}	t_print_state_arg;

void	print_state(t_cdx *pcdx, enum e_print_state print_state, int coder_num);

#endif
