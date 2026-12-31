.POSIX:
.SUFFIXES: .c .o

CC ?= cc
AR ?= ar

CFLAGS ?= -Wall -Wextra -ggdb3 -std=c89 -pedantic
LDFLAGS ?=

EXE=test
TEST_SRC = src/test/test.c
TEST_OBJ = $(TEST_SRC:.c=.o)

LIB=wree.a
LIB_SRC = src/wree.c
LIB_OBJ = $(LIB_SRC:.c=.o)

WBBA_DIR = wbba
WBBA_LIB = $(WBBA_DIR)/wbba.a
WBBA_URL = "https://github.com/Mekapaedia/wbba.git"
WBBA_INC = $(WBBA_DIR)/include

all: $(EXE)

tests: $(EXE)
	./$(EXE)

$(EXE): $(TEST_OBJ) $(LIB) $(WBBA_LIB)
	$(CC) $(LDFLAGS) $(WBBA_LIB) -o $@ $^

$(LIB): $(LIB_OBJ)
	$(AR) rcs $@ $^

$(WBBA_DIR):
	git clone $(WBBA_URL) $(WBBA_DIR)

$(WBBA_LIB): $(WBBA_DIR)
	$(MAKE) -C $(WBBA_DIR)

.c.o:
	$(CC) $(CFLAGS) -Iinclude -I$(WBBA_INC) -o $@ -c $<

clean:
	$(MAKE) -C $(WBBA_DIR) clean
	rm -rf $(EXE) $(LIB) $(TEST_OBJ) $(LIB_OBJ)
