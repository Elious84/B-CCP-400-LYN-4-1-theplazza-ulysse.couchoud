##
## EPITECH PROJECT, 2025
## Untitled (Workspace)
## File description:
## Makefile
##

SRC = ./src/Main.cpp\
	./src/Mutex.cpp\
	./src/pizza/Pizza.cpp\

OBJ_DIR = build
OBJ = $(SRC:./src/%.cpp=$(OBJ_DIR)/%.o)

NAME = plazza

FLAGS = -std=c++20 -Wall -Wextra -g3

all: $(NAME)

$(NAME): $(OBJ)
	g++ $(FLAGS) -o $(NAME) $(OBJ) -lconfig++

$(OBJ_DIR)/%.o: ./src/%.cpp
	@mkdir -p $(dir $@)
	g++ $(FLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re