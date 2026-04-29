/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_usage.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sukang <sukang@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/06 22:13:31 by sukang            #+#    #+#             */
/*   Updated: 2026/04/09 10:42:52 by sukang           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include "print_usage.h"

static void	_print_usage_1(char *program_name)
{
	fprintf(stderr, "Usage: %s <number_of_coders> <time_to_burnout> "
		"<time_to_compile> <time_to_debug> <time_to_refactor> "
		"<number_of_compiles_required> <dongle_cooldown> "
		"<scheduler> [use_print_state_ex]\n\n", program_name);
	fprintf(stderr, "Mandatory arguments:\n");
	fprintf(stderr, "  number_of_coders             "
		"Number of coders and available dongles.\n");
	fprintf(stderr, "  time_to_burnout (ms)         "
		"Max interval between compiles before a coder burns out.\n");
	fprintf(stderr, "  time_to_compile (ms)         "
		"Time taken to compile (requires 2 dongles).\n");
	fprintf(stderr, "  time_to_debug (ms)           "
		"Time spent in the debugging phase.\n");
	fprintf(stderr, "  time_to_refactor (ms)        "
		"Time spent in the refactoring phase.\n");
	fprintf(stderr, "  number_of_compiles_required  "
		"Total compiles per coder needed to finish simulation.\n");
	fprintf(stderr, "  dongle_cooldown (ms)         "
		"Cooldown period after a dongle is released.\n");
	fprintf(stderr, "  scheduler                    "
		"Arbitration policy: <fifo | edf>\n");
	fprintf(stderr, "                                 "
		"fifo: First In, First Out.\n");
	fprintf(stderr, "                                 "
		"edf: Earliest Deadline First (last_compile + burnout).\n");
}

static void	_print_usage_2(char *program_name)
{
	fprintf(stderr, "Optional arguments:\n");
	fprintf(stderr, "  use_print_state_ex           "
		"Enable extended output. [0 | 1].\n");
	fprintf(stderr, "Example:\n");
	fprintf(stderr, "  %s 4 390 90 100 100 10 10 fifo\n", program_name);
	fprintf(stderr, "  %s 4 405 90 100 100 10 10 edf 1\n", program_name);
}

void	print_usage(char *program_name)
{
	_print_usage_1(program_name);
	_print_usage_2(program_name);
}
