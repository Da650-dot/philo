NAME = philo

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread
INCLUDES = -I include

SRC_DIR = src
SRCS = main.c utils.c init.c routine.c simulation.c routine_actions.c monitor.c
OBJS = $(SRCS:.c=.o)
OBJS_WITH_DIR = $(addprefix $(SRC_DIR)/, $(OBJS))

all: $(NAME)

$(NAME): $(OBJS_WITH_DIR)
	$(CC) $(CFLAGS) $(OBJS_WITH_DIR) -o $(NAME)

$(SRC_DIR)/%.o: $(SRC_DIR)/%.c include/philo.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS_WITH_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
