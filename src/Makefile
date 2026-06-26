CC = gcc
CFLAGS = -Wall -Wextra -Werror
AR = ar
ARFLAGS = rcs

PROJECT_NAME = s21_decimal
LIB_NAME = $(PROJECT_NAME).a
TEST_BIN = tests_runner
GCOV_DIR = gcov_report

SRC_DIRS = arithmetic comparison convertors other_funcs helpers bigmaths
SRC_FILES = $(foreach dir,$(SRC_DIRS),$(wildcard $(dir)/*.c))
SRC_OBJS = $(SRC_FILES:.c=.o)

TEST_DIR = tests
TEST_FILES = $(wildcard $(TEST_DIR)/*.c)
TEST_OBJS = $(TEST_FILES:.c=.o)

UNAME = $(shell uname)

CHECK_CFLAGS = $(shell pkg-config --cflags check 2>/dev/null)
ifeq ($(CHECK_CFLAGS),)
  ifeq ($(UNAME), Darwin)
    CHECK_CFLAGS = -I/opt/homebrew/include
  endif
endif

CHECK_LIBS = $(shell pkg-config --libs check 2>/dev/null)
ifeq ($(CHECK_LIBS),)
  ifeq ($(UNAME), Darwin)
    CHECK_LIBS = -L/opt/homebrew/lib -lcheck -lm -lpthread
  else
    CHECK_LIBS = -lcheck -lm -lpthread -lrt -lsubunit
  endif
endif

ifeq ($(UNAME), Darwin)
  OPEN = open
else
  OPEN = xdg-open
endif

GCOV_FLAGS = --coverage -fprofile-arcs -ftest-coverage
GCOV_SRC_OBJS = $(SRC_FILES:.c=.gcov.o)
GCOV_TEST_OBJS = $(TEST_FILES:.c=.gcov.o)

.PHONY: all clean test s21_decimal.a gcov_report

all: $(LIB_NAME)

s21_decimal.a: $(SRC_OBJS)
	$(AR) $(ARFLAGS) $@ $^

$(LIB_NAME): s21_decimal.a

$(TEST_BIN): $(LIB_NAME) $(TEST_OBJS)
	$(CC) $(CFLAGS) $(CHECK_CFLAGS) $(TEST_OBJS) $(LIB_NAME) -o $@ $(CHECK_LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(TEST_OBJS): CFLAGS += $(CHECK_CFLAGS)
$(GCOV_TEST_OBJS): CFLAGS += $(CHECK_CFLAGS)

$(TEST_DIR)/%.o: $(TEST_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

test: $(TEST_BIN)
	./$(TEST_BIN)

%.gcov.o: %.c
	$(CC) $(CFLAGS) $(GCOV_FLAGS) -c $< -o $@

$(TEST_DIR)/%.gcov.o: $(TEST_DIR)/%.c
	$(CC) $(CFLAGS) $(CHECK_CFLAGS) $(GCOV_FLAGS) -c $< -o $@

gcov_report: $(GCOV_SRC_OBJS) $(GCOV_TEST_OBJS)
	$(CC) $(CFLAGS) $(CHECK_CFLAGS) $(GCOV_FLAGS) $(GCOV_TEST_OBJS) $(GCOV_SRC_OBJS) -o $(TEST_BIN)_gcov $(CHECK_LIBS)
	./$(TEST_BIN)_gcov
	lcov --capture --directory . --output-file coverage.info --ignore-errors mismatch,empty,inconsistent
	-lcov --remove coverage.info '*/tests/*' '/usr/*' '/opt/*' --output-file coverage.info --ignore-errors unused,empty
	genhtml coverage.info --output-directory $(GCOV_DIR) --ignore-errors inconsistent,empty 2>/dev/null || \
	genhtml coverage.info --output-directory $(GCOV_DIR)
	open gcov_report/index.html


clean:
	rm -f $(SRC_OBJS) $(TEST_OBJS) $(LIB_NAME) $(TEST_BIN)
	rm -f $(GCOV_SRC_OBJS) $(GCOV_TEST_OBJS)
	rm -f $(TEST_BIN)_gcov coverage.info
	rm -f $(SRC_FILES:.c=.gcno) $(SRC_FILES:.c=.gcda) $(SRC_FILES:.c=.gcov.gcda) $(SRC_FILES:.c=.gcov.gcno)
	rm -f $(TEST_FILES:.c=.gcno) $(TEST_FILES:.c=.gcda) $(TEST_FILES:.c=.gcov.gcda) $(TEST_FILES:.c=.gcov.gcno)
	rm -rf $(GCOV_DIR)
	rm -rf 
