/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   util_for.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/23 21:31:50 by sukang            #+#    #+#             */
/*   Updated: 2026/04/01 10:22:04 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "util_for.h"

int	ft_for(int start, int end, int (*func)(int i, void *arg), void *arg)
{
	int	i;
	int	ret;

	i = start;
	while (i < end)
	{
		ret = func(i, arg);
		if (0 != ret)
			return (ret);
		i++;
	}
	return (0);
}
