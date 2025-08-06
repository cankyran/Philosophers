NAME = philo

CC = cc
CFLAGS = -Wall -Wextra -Werror -fsanitize=thread -pthread

SRCS = philo.c utils.c routines.c set_structs.c thread_funcs.c

OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c philosophers.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
