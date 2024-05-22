CC = gcc
CFLAGS = -Wall -Wextra -std=c99

SRCS = main.c fichier_ip.c
OBJS = $(SRCS:.c=.o)
EXEC = ip_checker

.PHONY: all clean

all: $(EXEC)

$(EXEC): $(OBJS)
    $(CC) $(CFLAGS) $^ -o $@

%.o: %.c
    $(CC) $(CFLAGS) -c $< -o $@

clean:
    rm -f $(OBJS) $(EXEC)
