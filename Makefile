NAME = push_swap
NAME_B= checker 
# TODO remove -g
CFLAGS = -Wall -Werror -Wextra -g

CFILES = helper_a.c helper_b.c helper_c.c output_benchmark.c operation_push.c  operation_reverse_rotate.c  operation_rotate.c  operation_swap.c  parser.c  push_swap.c algorithm_simple.c algorithm_medium.c algorithm_complex.c
B_FILES = checker_bonus.c helper_a.c helper_b.c helper_c.c output_benchmark.c operation_push.c  operation_reverse_rotate.c  operation_rotate.c operation_swap.c parser.c algorithm_simple.c algorithm_medium.c algorithm_complex.c 
B_OBJS = $(B_FILES:.c=.o) 

OBJS = $(CFILES:.c=.o)

LIBFT = libft/libft.a

GET = get_next_line/get_next_line.o

HEADERS = push_swap.h checker_bonus.h get_next_line/get_next_line.h

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	cc $(CFLAGS) $(OBJS) $(LIBFT)  -o $@
%.o : %.c $(HEADERS)
	cc -c $(CFLAGS) -Ilibft  $< -o $@

$(LIBFT):
	make -C libft

clean:
	rm -f $(OBJS)
	make -C libft clean

fclean: clean
	rm -f $(NAME)
	make -C libft fclean

re: fclean all

$(B_OBJS): checker_bonus.h get_next_line/get_next_line.h

bonus: $(NAME_B) 

$(NAME_B): $(B_OBJS)
	make -C libft
	$(CC) $(CFLAGS) $(B_OBJS)  $(LIBFT) $(GET) -o $@

.PHONY: clean
