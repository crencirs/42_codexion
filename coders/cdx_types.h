/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cdx_types.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/26 12:08:33 by sukang            #+#    #+#             */
/*   Updated: 2026/04/09 10:16:31 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CDX_TYPES_H
# define CDX_TYPES_H

# include <unistd.h>
# include <pthread.h>
# include <time.h>
# include <sys/time.h>
# include "heap.h"
# include "util_pt.h"
# include "util_pt_mtx.h"

# define LEGACY_SPACE_NUM 27
# define CODER_SPACE "                  "

enum e_coder_state
{
	CODER_STATE_COM,
	CODER_STATE_DBG,
	CODER_STATE_REF,
	CODER_STATE_END,
};

typedef struct s_mtx
{
	t_smtx	smtx;
	int		i;
}	t_mtxm;

typedef struct s_coder
{
	struct s_cdx		*pcdx;
	int					num;
	t_spt				spt;
	t_mtxm				mtxm_state;
	t_mtxm				mtxm_com_cnt;
	t_smtx				smtx_last_tv;
	struct timeval		last_tv;
	struct timeval		usb_tv[2];
}	t_coder;

typedef struct s_usb
{
	struct s_cdx		*pcdx;
	int					num;
	t_smtx				smtx;
	struct timeval		last_tv;
	t_heap				*heap;
}	t_usb;

typedef struct s_cdx
{
	struct timeval	tv_start;

	long			coder_n;
	long			bur_ms;
	long			com_ms;
	long			dbg_ms;
	long			ref_ms;
	long			com_req_n;
	long			cod_ms;
	int				scheduler;
	int				use_print_state_ex;

	t_coder			*coders;
	t_usb			*usbs;
	t_spt			spt_mon;
	t_smtx			smtx_print;
	t_smtx			smtx_heap;
	t_mtxm			mtxm_exit;
	struct timeval	emp_tv;
}	t_cdx;

#endif
