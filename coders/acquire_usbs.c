/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   acquire_usbs.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/02 10:34:22 by sukang            #+#    #+#             */
/*   Updated: 2026/04/07 01:38:47 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "acquire_usbs.h"

t_usb	*get_usb_first(t_coder *pcoder)
{
	int	usb_num;

	if (0 == pcoder->num % 2)
	{
		if (1 == pcoder->pcdx->coder_n)
			return (NULL);
		usb_num = pcoder->num + 1;
		if (pcoder->num == pcoder->pcdx->coder_n)
			usb_num = 1;
	}
	else
	{
		usb_num = pcoder->num;
	}
	return (&pcoder->pcdx->usbs[usb_num - 1]);
}

t_usb	*get_usb_second(t_coder *pcoder)
{
	int	usb_num;

	if (0 == pcoder->num % 2)
	{
		usb_num = pcoder->num;
	}
	else
	{
		if (1 == pcoder->pcdx->coder_n)
			return (NULL);
		usb_num = pcoder->num + 1;
		if (pcoder->num == pcoder->pcdx->coder_n)
			usb_num = 1;
	}
	return (&pcoder->pcdx->usbs[usb_num - 1]);
}
