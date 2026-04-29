CC = cc
AR = ar
NAME = codexion

CFLAGS = -Wall -Wextra -Werror -pthread -g

SRCS_DIR = ./coders/

HEADERS = acquire_usbs.h \
	burn_out.h \
	cdx.h \
	cdx_types.h \
	cdx_utils.h \
	check_args.h \
	compile.h \
	do_work.h \
	heap.h \
	heap_compare.h \
	leave_work.h \
	monitor_burnout.h \
	prepare_usbs.h \
	print_usage.h \
	return_usbs.h \
	util_for.h \
	util_mem.h \
	util_mtxm.h \
	util_print.h \
	util_print_state.h \
	util_pt.h \
	util_pt_mtx.h \
	util_time.h

SRCS = acquire_usbs.c \
	burn_out.c \
	check_args.c \
	compile.c \
	compile_inner.c \
	do_work.c \
	heap_1.c \
	heap_2.c \
	heap_compare.c \
	leave_work.c \
	main.c \
	monitor_burnout.c \
	prepare_usbs.c \
	print_usage.c \
	return_usbs.c \
	util_for.c \
	util_mem.c \
	util_mtxm.c \
	util_print.c \
	util_print_state.c \
	util_pt.c \
	util_pt_mtx.c \
	util_time.c

OBJS = $(SRCS:%.c=$(SRCS_DIR)%.o)

all: $(NAME)

$(SRCS_DIR)%.o: $(SRCS_DIR)%.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

run: all
	./$(NAME)

norm:
	norminette -R CheckForbiddenSourceHeader coders/*.c coders/*.h

.PHONY: clean fclean re all run norm
