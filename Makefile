NAME		= push_swap
BONUS_NAME	= checker

CC			= cc
CFLAGS		= -Wall -Wextra -Werror
INCLUDES	= -I. -Ibonus -Ibonus/get_next_line

SRCS		= main.c \
			  bench/bench_ps.c \
			  bench/putstr_putnbr_err.c \
			  flags/adaptive.c \
			  flags/algo_helpers.c \
			  flags/complex.c \
			  flags/medium.c \
			  flags/simple.c \
			  flags/sorted_or_small.c \
			  operations/push_op.c \
			  operations/rev_rotate_op.c \
			  operations/rotate_op.c \
			  operations/swap_op.c \
			  parsing/init_freeyer.c \
			  parsing/parsing_all.c \
			  parsing/parsing_helpers.c \
			  utils/linked_lists.c \
			  utils/split_ps.c \
			  utils/substr_strcmp_strlen.c

BONUS_SRCS	= bonus/main_bonus.c \
			  bonus/get_next_line/get_next_line.c \
			  bonus/get_next_line/get_next_line_utils.c \
			  bench/bench_ps.c \
			  bench/putstr_putnbr_err.c \
			  flags/adaptive.c \
			  flags/algo_helpers.c \
			  flags/complex.c \
			  flags/medium.c \
			  flags/simple.c \
			  flags/sorted_or_small.c \
			  operations/push_op.c \
			  operations/rev_rotate_op.c \
			  operations/rotate_op.c \
			  operations/swap_op.c \
			  parsing/init_freeyer.c \
			  parsing/parsing_all.c \
			  parsing/parsing_helpers.c \
			  utils/linked_lists.c \
			  utils/split_ps.c \
			  utils/substr_strcmp_strlen.c

OBJS		= $(SRCS:.c=.o)
BONUS_OBJS	= $(BONUS_SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

bonus: $(BONUS_NAME)

$(BONUS_NAME): $(BONUS_OBJS)
	$(CC) $(CFLAGS) $(BONUS_OBJS) -o $(BONUS_NAME)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS) $(BONUS_OBJS)

fclean: clean
	rm -f $(NAME) $(BONUS_NAME)

re: fclean all

.PHONY: all bonus clean fclean re