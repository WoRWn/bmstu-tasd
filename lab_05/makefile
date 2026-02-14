CC := gcc
CFLAGS := -std=c99 -Werror -Wall -Wpedantic -Wextra -Wfloat-equal -Wfloat-conversion -Wvla -Iinc


OUT_DIR := out
SRC_DIR = src
UNIT_DIR := unit_tests

SRCS := $(wildcard $(SRC_DIR)/*.c)
UNIT_SRCS := $(wildcard $(UNIT_DIR)/*.c)
OBJS := $(SRCS:src/%.c=$(OUT_DIR)/%.o)
UNIT_OBJS := $(UNIT_SRCS:$(UNIT_DIR)/%.c=$(OUT_DIR)/%.o)
NO_MAIN_OBJS := $(filter-out $(OUT_DIR)/main.o, $(OBJS))

ifeq ($(mode), debug)
	CFLAGS += -g3
endif

ifeq ($(mode), release)
	CFLAGS += -DNDEBUG -g0
endif

app.exe: $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@ -lm

unit_tests.exe: $(NO_MAIN_OBJS) $(UNIT_OBJS)
	$(CC) $(CFLAGS) $^ -o $@ -lcheck -lpthread -lm -lrt

$(OUT_DIR)/%.o: src/%.c
	@mkdir -p $(OUT_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OUT_DIR)/%.o: unit_tests/%.c
	@mkdir -p $(OUT_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OUT_DIR)/%.d: src/%.c
	@mkdir -p $(OUT_DIR)
	$(CC) $(CFLAGS) -MM -MT $(@:.d=.o) $< > $@

NODEPS := clean func func-valgrind unit unit_valgrind

ifeq (0, $(words $(findstring $(MAKECMDGOALS), $(NODEPS))))
	-include $(OBJS:%.o=%.d)
endif

.PHONY: clean func unit unit_valgrind

clean:
	rm -rf $(OUT_DIR) *.exe

func: app.exe
	./func_tests/scripts/func_tests.sh

unit: unit_tests.exe
	./unit_tests.exe

unit_valgrind: unit_tests.exe
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --error-exitcode=1 ./unit_tests.exe