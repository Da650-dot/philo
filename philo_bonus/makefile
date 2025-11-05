NAME = philo_bonus

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread
INCLUDES = -I includes_bonus

SRC_DIR = src_bonus
SRC_FILES = main_bonus.c utils_bonus.c init_bonus.c routine_bonus.c simulation_bonus.c
SRCS = $(addprefix $(SRC_DIR)/, $(SRC_FILES))
OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

$(SRC_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re