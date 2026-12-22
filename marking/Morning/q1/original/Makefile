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

all: testQ1

testQ1: testQ1.c q1.c list.c list.h
	$(CC) $(CFLAGS) -o testQ1 testQ1.c q1.c list.c

clean:
	rm -rf testQ1 testQ1.dSYM tests/*.out
