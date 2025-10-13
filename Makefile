# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: boschwie <boschwie@student.42nice.fr>      +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/30 17:30:27 by boschwie          #+#    #+#              #
#    Updated: 2025/10/13 10:46:40 by boschwie         ###   ########.fr        #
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

ARGS		?= maps/subject.cub

NAME		:= cub3d

SRC_DIR		:= src

SRC			:= main.c					\
			   error.c					\
			   free.c					\
			   init.c					\
			\
			   menu/menu.c				\
			   menu/app.c				\
			\
			   parsing/map.c			\
			   parsing/parse_map.c		\
			   parsing/arguments.c		\
			   parsing/line_utils.c		\
			   parsing/map_reader.c		\
			   parsing/map_builder.c	\
			   parsing/map_utils.c		\
			\
			   render/render.c			\
			   render/texture.c			\
			\
			   helpers/string.c			\
			   helpers/split.c			\
			   helpers/char.c			\
			   helpers/string_array.c	\
			   helpers/memory.c			\
			\
			   debug/debug.c			\
			\

SRC			:= $(SRC:%=$(SRC_DIR)/%)

INC			:= inc

MLX_REPO	:= https://github.com/42Paris/minilibx-linux.git
MLX_DIR		:= mlx_linux
MLX_TARGET	:= $(MLX_DIR)/libmlx_Linux.a
MLX_FLAGS	:= -L $(MLX_DIR) -lmlx_Linux -lX11 -lXext

LIBS		:= $(MLX_TARGET)
LIB_DIRS	:= $(MLX_DIR)

BUILD_DIR	:= build
OBJ			:= $(SRC:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)

CC			:= cc
CFLAGS		:= -Wall -Wextra -Werror -g3
CPPFLAGS	:= $(INC:%=-I%)

LDFLAGS		:= -L $(LIB_DIRS)
LDLIBS		:= $(MLX_FLAGS)

MAKEFLAGS	+= --silent --no-print-directory

all		: $(NAME)

$(MLX_TARGET):
	printf "%-50b" "Compiling $(BOLD)MiniLibX... $(DEFAULT)"
	git clone $(MLX_REPO) $(MLX_DIR) 2> /dev/null
	$(MAKE) -C $(MLX_DIR) > /dev/null 2>&1
	echo "$(GREEN)$(DONE)$(DEFAULT)"

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	printf "%-50b" \
		"Compiling $(BOLD)$(patsubst $(SRC_DIR)/%,%,$<)... $(DEFAULT)"
	mkdir -p $(@D)
	$(CC) $(CFLAGS) $(CPPFLAGS) -o $@ -c $<
	echo "$(GREEN)$(DONE)$(DEFAULT)"

$(NAME): $(LIBS) $(OBJ)
	printf "%-50b" \
		"Compiling $(BOLD)$@... $(DEFAULT)"
	$(CC) $(LDFLAGS) $(OBJ) $(LDLIBS) -o $(NAME)
	echo "$(GREEN)$(DONE)$(DEFAULT)"

bonus	: all

clean	:
	printf "%-55b" "$(RED)Deleting $(BOLD)objects... $(DEFAULT)"
	rm -rf $(BUILD_DIR)
	@if [ -d "$(LIB_DIRS)" ]; then \
		$(MAKE) clean -C $(LIB_DIRS) > /dev/null; \
	fi
	echo "$(GREEN)$(DONE)$(DEFAULT)"

fclean	: clean
	printf "%-55b" "$(RED)Deleting $(BOLD)executables... $(DEFAULT)"
	@if [ -d "$(LIB_DIRS)" ]; then \
		rm -rf $(LIB_DIRS); \
	fi
	rm -f $(NAME)
	echo "$(GREEN)$(DONE)$(DEFAULT)"

re		: fclean all

run		: all
	./$(NAME) $(ARGS)

runv	: all
	valgrind \
		--leak-check=full --show-leak-kinds=all --track-fds=all	\
		--track-origins=yes	\
		./$(NAME) $(ARGS)

norm	:
	printf "%-55b" "Checking $(BOLD)Norminette $(DEFAULT)...";
	NORM_OUTPUT=$$(norminette -R CheckForbiddenSourceHeader $(SRC_DIR) $(INC) 2>&1); \
	ERRORS=$$(echo "$$NORM_OUTPUT" | grep -Ew "\w*.c: E|Error" || true); \
	if [ -n "$$ERRORS" ]; then \
		echo ""; \
		echo "$$ERRORS" | grep -Ew "\w*.c: E|Error" --color="always"; \
	else \
		echo "" ;\
		printf "%-55b" "👏$(BOLD)$(GREEN) Norm is okay$(DEFAULT)"; \
		echo "$(GREEN)$(DONE)$(DEFAULT)"; \
	fi

.PHONY: all bonus clean fclean re run runv norm
