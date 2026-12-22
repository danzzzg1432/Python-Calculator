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

all: testQ4

testQ4: testQ4.c q4.c
	$(CC) $(CFLAGS) -o testQ4 testQ4.c q4.c

clean:
	rm -rf testQ4 testQ4.dSYM tests/*.out
