NAME := philo

CC := cc
CFLAGS := -Wall -Werror -Wextra -g3 -Iphilo -fsanitize=address,undefined

SRC := 	001_main.c 002_check_args.c 003_init_args.c 004_init_mutex.c 005_monitor.c 006_routine.c 007_routine_2.c 008_free.c 009_utils.c

OBJ := $(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re bonus