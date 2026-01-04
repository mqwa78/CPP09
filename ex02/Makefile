# Variables
NAME        = PmergeMe
SRCS        = main.cpp PmergeMe.cpp
OBJS        = $(SRCS:.cpp=.o)
CXX         = c++
CXXFLAGS    = -Wall -Wextra -Werror -std=c++98 -I.

# Rules
all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(OBJS) -o $(NAME)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re