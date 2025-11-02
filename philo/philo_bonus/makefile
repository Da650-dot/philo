NAME = philo_bonus

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread
INCLUDES = -I includes_bonus

SRC_DIR = src_bonus
SRCS = main_bonus.c utils_bonus.c init_bonus.c routine_bonus.c simulation_bonus.c
OBJS = $(SRCS:.c=.o)
OBJS_WITH_DIR = $(addprefix $(SRC_DIR)/, $(OBJS))

# Remove a regra padrão e não define DEFAULT_GOAL
.DEFAULT_GOAL := help

help:
	@echo "Use 'make bonus' to compile the program"

bonus: $(NAME)

$(NAME): $(OBJS_WITH_DIR)
	$(CC) $(CFLAGS) $(OBJS_WITH_DIR) -o $(NAME)

$(SRC_DIR)/%.o: $(SRC_DIR)/%.c includes_bonus/philo_bonus.h
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS_WITH_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean bonus

.PHONY: help bonus clean fclean re