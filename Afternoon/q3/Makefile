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

all: testQ3

testQ3: testQ3.c q3.c Graph.c Pq.c Graph.h Pq.h
	$(CC) $(CFLAGS) -o testQ3 testQ3.c q3.c Graph.c Pq.c

clean:
	rm -rf testQ3 testQ3.dSYM tests/*.out
