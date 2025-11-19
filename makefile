CC = gcc
CFLAGS = -Wall -Wextra -O2 -Iinclude
AR = ar
ARFLAGS = rcs

SRC_DIR = src
OBJ_DIR = obj
LIB_DIR = lib
TEST_DIR = test
INCLUDE_DIR = include

LIB = $(LIB_DIR)/libgraph.a
OBJS = $(OBJ_DIR)/graph.o
ifeq ($(OS),Windows_NT)
    EXE_EXT = .exe
else
    EXE_EXT =
endif
TEST = $(TEST_DIR)/run$(EXE_EXT)
TEST_OBJS = $(OBJ_DIR)/test.o

ifeq ($(OS),Windows_NT)
    RM = del /q
    MKDIR = mkdir
    FIXPATH = $(subst /,\,$1)
else
    RM = rm -f
    MKDIR = mkdir -p
    FIXPATH = $1
endif

all: $(LIB) $(TEST)

$(OBJ_DIR):
	$(MKDIR) $(call FIXPATH,$(OBJ_DIR))

$(LIB_DIR):
	$(MKDIR) $(call FIXPATH,$(LIB_DIR))

$(OBJ_DIR)/graph.o: $(SRC_DIR)/graph.c $(INCLUDE_DIR)/graph.h | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(LIB): $(OBJ_DIR)/graph.o | $(LIB_DIR)
	$(AR) $(ARFLAGS) $(LIB) $(OBJ_DIR)/graph.o

$(OBJ_DIR)/test.o: $(TEST_DIR)/test.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(TEST): $(TEST_OBJS) $(LIB)
	$(CC) $(TEST_OBJS) $(LIB) -o $(TEST)

clean:
	-$(RM) $(call FIXPATH,$(OBJ_DIR)/*)
	-$(RM) $(call FIXPATH,$(TEST))
	-$(RM) $(call FIXPATH,$(LIB))

run: all
	$(TEST)

.PHONY: all clean run
