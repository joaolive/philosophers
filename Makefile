# Executables
NAME = philo

# Colors
CC_PINK = \033[38;2;255;121;198m
CC_BLUE = \033[38;2;139;233;253m
CC_YELLOW = \033[38;2;241;250;140m
RESET = \033[0m

# Tools
CC = cc
AR = ar rcs
RM = rm -rf

# Directories
SRC_DIR = src
OBJ_DIR = obj

# Flags and Includes
CCFLAGS = -Wall -Wextra -Werror -g -pthread
DEPFLAGS = -MMD -MP
CPPFLAGS = -Iinclude

# Source files
NAME_SRC = $(addprefix $(SRC_DIR)/, $(addsuffix .c, main monitor philo_utils philo setup utils validate))

# Object files
NAME_OBJS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(NAME_SRC))

# Dependencies
DEPS = $(NAME_OBJS:.o=.d)

all: $(NAME)

# Mandatory
$(NAME): $(NAME_OBJS)
	@$(CC) $(NAME_OBJS) -o $@
	@echo "🎉 $@ compiled successfully! 🎊"

-include $(DEPS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	@printf "  $(CC_BLUE)[CC]$(RESET) $(CC_YELLOW)Compiling$(RESET) $(CC_PINK)PHILOSOPHERS$(RESET) $(CC_YELLOW)module$(RESET) $(CC_BLUE)%-28s$(RESET) -> $(CC_PINK)%s$(RESET)\n" $< $@
	@$(CC) $(CCFLAGS) $(DEPFLAGS) $(CPPFLAGS) -c $< -o $@

# Cleaning Rules
clean:
	@$(RM) $(OBJ_DIR)
	@echo "🧼 Object files cleaned!"

fclean: clean
	@$(RM) $(NAME)
	@echo "🧹 Full clean complete!"

re: fclean all
	@echo "🚀 Project has been rebuilt from scratch!"

# PHONY Targets
.PHONY: all clean fclean re
