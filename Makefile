##
## EPITECH PROJECT, 2025
## raytracer
## File description:
## Makefile
##

# COMPILER
CXX =	g++
AR	=	ar

# EXECUTABLE
NAME		=	raytracer
LIB_NAME	=	lib.a

# HEADERS
INCLUDE_DIR 	=	include
INCLUDES		=	$(addprefix -I, $(shell find $(INCLUDE_DIR) -type d))

# SOURCE
SRC_DIR		=	source
SRCS		=	$(shell find $(SRC_DIR) -name "*.cpp" -not -path "$(PLUGINS_IN_DIR)/*")
OBJS		=	$(SRCS:.cpp=.o)

# LIBRARY
LIB_DIRS		=	$(SRC_DIR)/utils $(SRC_DIR)/managers $(SRC_DIR)/math $(SRC_DIR)/parsing
LIB_SRCS		=	$(shell find $(LIB_DIRS) -name '*.cpp')
LIB_OBJS		=	$(LIB_SRCS:.cpp=.o)

# PLUGINS
PLUGINS_IN_DIR	=	source/plugins
PLUGINS_OUT_DIR =	plugins
PLUGINS_SRCS	=	$(shell find $(PLUGINS_IN_DIR) -name "*.cpp")
PLUGINS_NAMES	=	$(notdir $(basename $(PLUGINS_SRCS)))
PLUGINS			=	$(addprefix $(PLUGINS_OUT_DIR)/, $(addsuffix .so, $(PLUGINS_NAMES)))

# FLAGS
CXXFLAGS	=	$(INCLUDES) -Wall -Werror -Wextra -fPIC -g3
LDFLAGS		=	-lsfml-graphics -lsfml-window -lsfml-system -lconfig++

all:	$(NAME) $(LIB_NAME) $(PLUGINS)

$(NAME):	$(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

$(LIB_NAME):	$(LIB_OBJS)
	$(AR) rcs $@ $^

$(PLUGINS_OUT_DIR)/%.so:	$(PLUGINS_IN_DIR)/*/%.cpp
	$(CXX) $(CXXFLAGS) -shared -o $@ $< $(LIB_NAME) $(LDFLAGS)

clean:
	$(RM) $(OBJS) $(LIB_OBJS)
	$(RM) $(PLUGINS)
	$(RM) $(LIB_NAME)

fclean:	clean
	$(RM) $(NAME)

re:	fclean all

.PHONY:	all clean fclean re
