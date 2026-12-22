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

all: testQ5

testQ5: testQ5.c q5.c bst.c HashTable.c bst.h HashTable.h
	$(CC) $(CFLAGS) -o testQ5 testQ5.c q5.c bst.c HashTable.c

clean:
	rm -rf testQ5 testQ5.dSYM tests/*.out
