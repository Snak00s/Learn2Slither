CXX				= c++
CXXFLAGS		= -Wall -Werror -Wextra -std=c++20 -O3

SDLFLAGS			= -lSDL2 -lGL -lSDL2_ttf
HEADERS			= ./includes/
SRC_DIR			= ./srcs/
OBJ_DIR			= ./objs/

CXXFLAGS += -I$(HEADERS)

SRCS			= main.cpp	\
					utils.cpp	\
					class/Parser.cpp	\
					class/Engine/Text.cpp	\
					class/Engine/Glyph.cpp	\
					class/Engine/DynText.cpp	\
					class/Engine/Button.cpp	\
					class/Engine/Slider.cpp	\
					class/Engine/Hud.cpp	\
					class/Engine/Engine.cpp	\
					class/Engine/Display.cpp	\
					class/Engine/InputsState.cpp	\
					class/Project.cpp	\
					class/Game.cpp	\
					class/Board.cpp	\
					class/Snake.cpp \
					class/Agent.cpp	\
					class/Interpreter.cpp

OBJS			= $(patsubst %.cpp, $(OBJ_DIR)%.o, $(SRCS))
DEPS			= $(OBJS:.o=.d)

NAME			= Learn2Slither

all: $(NAME)

$(NAME): $(OBJS)
		$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME) $(SDLFLAGS)
# 		$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

$(OBJ_DIR)%.o: $(SRC_DIR)%.cpp
		@mkdir -p $(dir $@)
		$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
		rm -rf $(OBJ_DIR)

fclean: clean
		rm -rf $(NAME)

re: fclean all

-include $(DEPS)

.PHONY: all clean fclean re