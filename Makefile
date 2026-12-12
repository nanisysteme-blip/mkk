NAME = push_swap

# TODO remove -g
CFLAGS = -Wall -Werror -Wextra -g

CFILES = helper_a.c helper_b.c helper_c.c output_benchmark.c operation_push.c  operation_reverse_rotate.c  operation_rotate.c  operation_swap.c  parser.c  push_swap.c algorithm_simple.c algorithm_medium.c algorithm_complex.c

OBJS = $(CFILES:.c=.o)

LIBFT = libft/libft.a

HEADERS = push_swap.h

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	cc $(CFLAGS) $(OBJS) $(LIBFT)  -o $@

%.o : %.c $(HEADERS) 
	cc -c $(CFLAGS) -Ilibft $< -o $@

$(LIBFT):
	make -C libft 

clean:
	rm -f $(OBJS)
	make -C libft clean

fclean: clean
	rm -f $(NAME)
	make -C libft fclean

re: fclean all

.PHONY: clean
