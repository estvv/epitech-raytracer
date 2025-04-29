##
## EPITECH PROJECT, 2025
## raytracer
## File description:
## Makefile
##

# COMPILER
CXX	=	g++

# EXECUTABLE
BINARY	=	raytracer

# DIRECTORIES
INCLUDE_DIR	=	include
SRC_DIR		=	source

# INCLUDE FILES
INCLUDE_FLAGS	=	$(addprefix -I, $(shell find $(INCLUDE_DIR) -type d))

# SOURCE FILES
SRC_FILES		=	$(shell find $(SRC_DIR) -name "*.cpp" -not -path "$(PLUGINS_DIR)/*")

# OBJECTS FILES
OBJECTS		=	$(SRC_FILES:.cpp=.o)

# FLAGS
CXXFLAGS	=	$(INCLUDE_FLAGS) -lconfig++ -Wall -Werror -Wextra -W -fPIC -g3

all: $(BINARY)

$(BINARY): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

clean:
	$(RM) $(OBJECTS)
	$(RM) vgcore.*

fclean: clean
	$(RM) $(BINARY)

re: fclean all

.PHONY: all clean fclean re run
