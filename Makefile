
#VALGRIND = valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --suppressions=ignore.txt
#VALGRIND valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --suppressions=ignore.txt --track-fds=yes --trace-children=yes ./minishell
#test:
#	$(VALGRIND) ./votre_executable
CFLAGS  = -Wall -Wextra  -Werror
LDFLAGS = -g3 -lreadline

# Paths
SRC_PATH = src/
OBJ_PATH = obj/
LIBFT_PATH = libft/

# Libraries and flags
LIBFT = $(LIBFT_PATH)libft.a

# Source files
MINISHELL_SRC = minishell.c minishell_utils_next.c minishell_utils.c expend.c expend_next.c cd.c utils.c signal.c pipex_utils.c echo.c lst_ultils.c export.c cmd_split.c exit.c split_world.c parse.c utils_next.c print_env.c plus.c built_in_handler_next.c \
				check_built_in_handler.c check_built_in_handler_next.c exec_area_handler.c free_intel_utils.c pipe_handler.c pipex_handler_next.c str_handler.c updater_redir.c redir_saver.c redir_manager.c align.c signal_utils.c herdoc.c \

# Object files
MINISHELL_OBJS = $(addprefix $(OBJ_PATH), $(MINISHELL_SRC:.c=.o))

# Output
MINISHELL_NAME = minishell

# Rules
all: $(LIBFT) $(MINISHELL_NAME)

# Build the binary
$(MINISHELL_NAME): $(MINISHELL_OBJS) $(LIBFT)
	$(MAKE) -C $(LIBFT_PATH)  # Compile libft if necessary
	$(CC) $(CFLAGS) $(MINISHELL_OBJS) $(LIBFT) $(LDFLAGS) -o $(MINISHELL_NAME) -g3

# Build the object files
$(OBJ_PATH)%.o: $(SRC_PATH)%.c
	@mkdir -p $(OBJ_PATH) # Create obj directory if it doesn't exist
	$(CC) $(CFLAGS) -g3 -c $< -o $@

# Build the libft library
$(LIBFT):
	$(MAKE) -C $(LIBFT_PATH)

# Cleaning rules
clean:
	$(RM) -r $(OBJ_PATH)
	$(MAKE) -C $(LIBFT_PATH) clean

fclean: clean
	$(RM) $(MINISHELL_NAME)
	$(MAKE) -C $(LIBFT_PATH) fclean

re: fclean all

.PHONY: all clean fclean re