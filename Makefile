##
## EPITECH PROJECT, 2025
## Untitled (Workspace)
## File description:
## Makefile
##

SRC = ./src/Main.cpp\
	./src/Cook.cpp\
	./src/IPC.cpp\
	./src/Kitchen.cpp\
	./src/OrderParser.cpp\
	./src/Pizza.cpp\
	./src/Process.cpp\
	./src/Reception.cpp\
	./src/ThreadPool.cpp\

OBJ_DIR = build
OBJ = $(SRC:./src/%.cpp=$(OBJ_DIR)/%.o)

NAME = plazza

FLAGS = -std=c++20 -Wall -Wextra -g3 -Iinclude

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