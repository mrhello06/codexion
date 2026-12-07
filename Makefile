NAME		= codexion

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -pthread
DEPFLAGS	= -MMD -MP

SRCS		= src/main.c \
			  src/monitor.c \
			  src/parsing.c \
			  src/programmer.c \
			  src/scheduler.c \
			  src/heap.c \
			  src/heap_helpers.c \
			  src/helpers.c \
			  src/dongle.c \
			  src/initializations.c

OBJS		= $(SRCS:.c=.o)
DEPS		= $(SRCS:.c=.d)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(DEPS)

fclean: clean
	rm -f $(NAME)

re: fclean all

-include $(DEPS)

.PHONY: all clean fclean re