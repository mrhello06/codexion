NAME		= codexion

CC			= cc
CFLAGS		= -Wall -Wextra -Werror -pthread
DEPFLAGS	= -MMD -MP

SRCS		= main.c \
			  monitor.c \
			  parsing.c \
			  programmer.c \
			  scheduler.c \
			  heap.c \
			  heap_helpers.c \
			  helpers.c \
			  dongle.c \
			  initializations.c \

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