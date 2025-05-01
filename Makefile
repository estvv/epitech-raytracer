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
SRCS		=	$(shell find $(SRC_DIR) -name "*.cpp")
OBJS		=	$(SRCS:.cpp=.o)

# LIBRARY
LIB_DIRS		=	$(SRC_DIR)/utils $(SRC_DIR)/patterns $(SRC_DIR)/math
LIB_SRCS		=	$(shell find $(LIB_DIRS) -name '*.cpp')
LIB_OBJS		=	$(LIB_SRCS:.cpp=.o)

# PLUGINS
PLUGINS_IN_DIR	=	source/plugins
PLUGINS_OUT_DIR =	plugins
PLUGIN_SRCS	=	$(notdir $(basename $($(shell find $(PLUGINS_IN_DIR) -name "*.cpp"))))
PLUGINS_OBJS	=	$(addprefix $(PLUGINS_OUT_DIR)/,$(addsuffix .so,$(PLUGIN_SRCS)))

# FLAGS
CXXFLAGS	=	$(INCLUDES) -lconfig++ -Wall -Werror -Wextra -fPIC -g3

all:	$(NAME) $(PLUGINS_OBJS) $(LIB_NAME)

$(NAME):	$(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(LIB_NAME):	$(LIB_OBJS)
	$(AR) rcs $@ $^

$(PLUGINS_OUT_DIR)/%.so:
	$(CXX) $(CXXFLAGS) -shared -o $@ $(filter %/$*.cpp,$(PLUGINS_SRC)) $(LIB_NAME)

clean:
	$(RM) $(OBJS)
	$(RM) $(PLUGINS_OBJS)
	$(RM) $(LIB_NAME)

fclean:	clean
	$(RM) $(NAME)

re:	fclean all

.PHONY:	all clean fclean re
