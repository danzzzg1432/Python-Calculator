# COMP2521 26T3 - Final Exam (practice reconstruction)

# !!! DO NOT MODIFY THIS FILE !!!

CC = clang
CFLAGS = -Wall -Wvla -Werror -gdwarf-4

########################################################################

.PHONY: all asan msan nosan clean

asan: CFLAGS += -fsanitize=address,undefined
asan: all

# Linux only
msan: CFLAGS += -fsanitize=memory,undefined -fsanitize-memory-track-origins
msan: all

nosan: all

########################################################################

all: testQ2

testQ2: testQ2.c q2.c bst.c list.c Queue.c bst.h list.h Queue.h
	$(CC) $(CFLAGS) -o testQ2 testQ2.c q2.c bst.c list.c Queue.c

clean:
	rm -rf testQ2 testQ2.dSYM tests/*.out
