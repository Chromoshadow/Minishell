# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/01/06 13:38:17 by mlaurent          #+#    #+#              #
#    Updated: 2025/05/17 14:18:12 by mlaurent         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell

CC = clang
CFLAGS = -Wall -Wextra -Werror -g -Iinclude -Isrc -O3
LDFLAGS = -lreadline

LIBFT_DIR = Libft
SRC_DIR = Src
OBJ_DIR = obj

VPATH = Src

SRC_FILES = main.c \
			environment1.c environment2.c \
			builtin.c builtin_cd.c builtin_echo.c builtin_env.c builtin_exit.c builtin_export.c builtin_pwd.c builtin_unset.c \
			signal.c signal2.c\
			validate_pipes.c \
			process_line.c \
			execution.c \
			environment_variables1.c environment_variables2.c environment_variables3.c environment_variables4.c environment_variables5.c \
			quotes_removal.c \
			split_else.c \
			split_pipes.c \
			tokens.c \
			meta.c \
			tokens_else.c \
			exit.c \
			cleanup.c \
			make_commands.c \
			heredoc.c \
			heredoc_utils.c \
			heredoc_utils2.c \
			redirections.c \
			commands_utils.c \
			find_path.c \
			find_path_utils.c \
			close_fds.c \
			handle_execution.c \
			exec_utils.c \
			execve.c 
			

CFLAGS += -I $(LIBFT_DIR)

OBJ_FILES = $(SRC_FILES:%.c=$(OBJ_DIR)/%.o)

LIBFT = $(LIBFT_DIR)/libft.a

MAKE_LIB = make --no-print-directory -C

all: $(LIBFT) $(NAME)

$(LIBFT):
	$(MAKE_LIB) $(LIBFT_DIR)

$(OBJ_DIR)/%.o: %.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(OBJ_FILES)
	$(CC) $(CFLAGS) $(OBJ_FILES) $(LIBFT) $(LDFLAGS) -o $@

clean:
	$(MAKE_LIB) $(LIBFT_DIR) clean
	rm -rf $(OBJ_DIR)

fclean: clean
	$(MAKE_LIB) $(LIBFT_DIR) fclean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re