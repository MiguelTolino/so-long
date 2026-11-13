# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: migueltolino <migueltolino@student.42.f    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2020/06/24 16:04:19 by user42            #+#    #+#              #
#    Updated: 2026/11/13 12:00:00 by migueltolino     ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# USAGE:
# make          # compile libft, minilibx and the game
# make test     # build the map checker and run tests/run_tests.sh
# make clean    # remove object files
# make fclean   # remove object files, libraries and executables
# make re       # recompile everything from scratch
# make debug    # recompile everything with debug symbols

# Colors
GREEN := \033[0;32m
YELLOW := \033[0;33m
RED := \033[0;31m
RESET := \033[0m

# Names
NAME := so_long
CHECKER := tests/check_map

# Directories
SRC_DIR := src
OBJ_DIR := obj
LIBFT_DIR := lib/libft
MLX_DIR := lib/minilibx_opengl

# Sources: CORE_FILES have no graphics logic and are shared with the checker
CORE_FILES := cleanup.c errors.c parse_map.c path_check.c read_file.c \
	validate_map.c
GAME_FILES := draw.c game.c hooks.c main.c render.c sprites.c

CORE_OBJS := $(addprefix $(OBJ_DIR)/, $(CORE_FILES:.c=.o))
GAME_OBJS := $(addprefix $(OBJ_DIR)/, $(GAME_FILES:.c=.o))
CHECKER_OBJ := $(OBJ_DIR)/tests/check_map.o
DEPS := $(CORE_OBJS:.o=.d) $(GAME_OBJS:.o=.d) $(CHECKER_OBJ:.o=.d)

# Compiler and flags
CC := gcc
CFLAGS := -Wall -Wextra -Werror
INCLUDES := -I$(SRC_DIR) -I$(LIBFT_DIR)/includes -I$(MLX_DIR)
DEPFLAGS := -MMD -MP
RM := rm -rf

# Libraries
LIBFT := $(LIBFT_DIR)/libft.a
MLX := $(MLX_DIR)/libmlx.a
LDFLAGS := -L$(LIBFT_DIR) -lft -L$(MLX_DIR) -lmlx \
	-framework OpenGL -framework AppKit

# Default target
all: $(NAME)

# Link the final executable
$(NAME): $(CORE_OBJS) $(GAME_OBJS) $(LIBFT) $(MLX)
	@$(CC) $(CFLAGS) $(CORE_OBJS) $(GAME_OBJS) -o $@ $(LDFLAGS)
	@echo "$(GREEN)Executable $(NAME) created$(RESET)"

# Libraries: the sub-makes run every time but only touch the .a if needed,
# so editing a libft/minilibx source triggers a relink and nothing else does
$(LIBFT): FORCE
	@$(MAKE) -s -C $(LIBFT_DIR)

$(MLX): FORCE
	@out=$$($(MAKE) -s -C $(MLX_DIR) 2>&1) || { echo "$$out"; exit 1; }

FORCE:

# Compile object files (and track header dependencies in the .d files)
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	@$(CC) $(CFLAGS) $(DEPFLAGS) $(INCLUDES) -c $< -o $@
	@echo "$(YELLOW)Creating object file: $@$(RESET)"

$(OBJ_DIR)/tests/%.o: tests/%.c
	@mkdir -p $(@D)
	@$(CC) $(CFLAGS) $(DEPFLAGS) $(INCLUDES) -c $< -o $@
	@echo "$(YELLOW)Creating object file: $@$(RESET)"

# Map checker: runs only the parsing/validation, no window
$(CHECKER): $(CORE_OBJS) $(CHECKER_OBJ) $(LIBFT) $(MLX)
	@$(CC) $(CFLAGS) $(CORE_OBJS) $(CHECKER_OBJ) -o $@ $(LDFLAGS)

test: $(NAME) $(CHECKER)
	@sh tests/run_tests.sh

# Clean object files
clean:
	@$(RM) $(OBJ_DIR)
	@$(MAKE) -s -C $(LIBFT_DIR) clean
	@echo "$(RED)All object files have been removed$(RESET)"

# Clean object files, libraries and executables
fclean: clean
	@$(RM) $(NAME) $(CHECKER)
	@$(MAKE) -s -C $(LIBFT_DIR) fclean
	@$(MAKE) -s -C $(MLX_DIR) clean >/dev/null
	@echo "$(RED)Executables and libraries have been removed$(RESET)"

# Recompile everything from scratch
re: fclean all

# Debug target
debug: CFLAGS += -g
debug: re

-include $(DEPS)

.PHONY: all clean fclean re debug test FORCE
