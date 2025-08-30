# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/30 17:30:27 by boschwie          #+#    #+#              #
#    Updated: 2025/08/30 17:42:36 by boschwie         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

DEFAULT		:= \033[0m
BOLD		:= \033[1m

BLUE		:= \033[34m
CYAN		:= \033[36m
GREEN		:= \033[32m
MAGEN		:= \033[35m
RED			:= \033[31m
YELL		:= \033[1;33m

DONE		:= ✅


NAME		:= cub3D

SRC_DIR		:= src
SRC			:= main.c	\

SRC			:= $(SRC:%=$(SRC_DIR)/%)

INC			:= inc

# LIB			:= $(MLX_DIR)
# LIB_TARGET	:= .a

MLX_REPO = https://github.com/42Paris/minilibx-linux.git
MLX_DIR = mlx_linux
MLXFLAGS = -L $(MLX_DIR) -lmlx_Linux -lX11 -lXext -L$(LIB_D) -lft

BUILD_DIR	:= build
OBJ			:= $(SRC:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

CC			:= cc
CFLAGS		:= -Wall -Wextra -Werror -g3
CPPFLAGS	:= $(INC:%=-I%)

LDFLAGS		:= $(addprefix -L,$(dir $(LIB_TARGET)))
LDLIBS		:= $(addprefix -l,$(LIB))

MAKEFLAGS	+= --silent --no-print-directory

all		: $(NAME)

$(MLX_DIR):
		printf "%-50b" \
		"Compiling $(BOLD)$@... $(DEFAULT)"
		git clone $(MLX_REPO) $(MLX_DIR)
		@$(MAKE) -C $(MLX_DIR)
		echo "$(GREEN)$(DONE)$(DEFAULT)"

# $(LIB_TARGET):
# 	printf "%-50b" "Compiling $(@F)... "
# 	$(MAKE) -C $(@D) > /dev/null
# 	touch $@
# 	echo "$(GREEN)$(DONE)$(DEFAULT)"

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	printf "%-50b" \
		"Compiling $(BOLD)$(patsubst $(SRC_DIR)/%,%,$<)... $(DEFAULT)"
	mkdir -p $(@D)
	$(CC) $(CFLAGS) $(CPPFLAGS) -o $@ -c $<
	echo "$(GREEN)$(DONE)$(DEFAULT)"

$(NAME): $(MLX_DIR) $(OBJ)
	printf "%-50b" \
		"Compiling $(BOLD)$@... $(DEFAULT)"
	$(CC) $(LDFLAGS) $(OBJ) $(LDLIBS) -o $(NAME)
	echo "$(GREEN)$(DONE)$(DEFAULT)"

bonus	: all

clean	:
	printf "%-55b" "$(RED)Deleting $(BOLD)objects... $(DEFAULT)"
	rm -rf $(BUILD_DIR) $(MLX_DIR)
	echo "$(GREEN)$(DONE)$(DEFAULT)"

fclean	: clean
	printf "%-55b" "$(RED)Deleting $(BOLD)executables... $(DEFAULT)"
	rm -f $(NAME)
	echo "$(GREEN)$(DONE)$(DEFAULT)"

re		: fclean all

run		: all
	./$(NAME)

runv	: all
	valgrind \
		--leak-check=full --show-leak-kinds=all --track-fds=all	\
		--suppressions=valgrind.supp							\
		./$(NAME)

norm   :
	norminette -R CheckForbiddenSourceHeader $(SRC) $(INC)		\
	| grep -Ew "\w*.c: E|Error" --color="always"


.PHONY: all bonus clean fclean re run runv norm
