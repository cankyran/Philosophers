NAME        := philo
CC          := cc
CFLAGS      := -Wall -Wextra -Werror -Iincludes
RM          := rm -f

SRC_DIR     := src
INC_DIR     := includes

SRCS        := \
	$(SRC_DIR)/main.c \
	$(SRC_DIR)/parse.c \
	$(SRC_DIR)/init.c \
	$(SRC_DIR)/time.c \
	$(SRC_DIR)/print.c \
	$(SRC_DIR)/philo_routine.c \
	$(SRC_DIR)/monitor.c \
	$(SRC_DIR)/utils.c

OBJS        := $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c $(INC_DIR)/philo.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re