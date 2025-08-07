# POS Simulator Makefile

# Compiler settings
CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -O2 -g
LDFLAGS = 

TARGET = pos_simulator

SRCDIR = src
INCDIR = include

# Source files
SOURCES = main.c \
          $(SRCDIR)/base.c \
          $(SRCDIR)/iso8583.c \
          $(SRCDIR)/fsm.c \
          $(SRCDIR)/logging.c \
          $(SRCDIR)/cli.c

# Object files
OBJECTS = $(SOURCES:.c=.o)
OBJECTS_NO_MAIN = $(filter-out main.o, $(OBJECTS))

# Header files
HEADERS = $(INCDIR)/base.h \
          $(INCDIR)/iso8583.h \
          $(INCDIR)/fsm.h \
          $(INCDIR)/logging.h \
          $(INCDIR)/cli.h

all: $(TARGET)

# Build the main executable
$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)
	@echo "Build completed: $(TARGET)"

# Compile source files
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -I$(INCDIR) -c $< -o $@

demo: $(TARGET)
	@echo "Running demo mode..."
	./$(TARGET) demo

# Test targets
test: test_luhn test_pan_masking test_fsm test_iso8583 test_flash
	@echo "All tests completed"

test_luhn: $(OBJECTS_NO_MAIN)
	$(CC) $(CFLAGS) -I$(INCDIR) -o test_luhn tests/test_luhn.c $(OBJECTS_NO_MAIN)
	@echo "Running Luhn algorithm tests..."
	./test_luhn

test_pan_masking: $(OBJECTS_NO_MAIN)
	$(CC) $(CFLAGS) -I$(INCDIR) -o test_pan_masking tests/test_pan_masking.c $(OBJECTS_NO_MAIN)
	@echo "Running PAN masking tests..."
	./test_pan_masking

test_fsm: $(OBJECTS_NO_MAIN)
	$(CC) $(CFLAGS) -I$(INCDIR) -o test_fsm tests/test_fsm.c $(OBJECTS_NO_MAIN)
	@echo "Running FSM tests..."
	./test_fsm

test_iso8583: $(OBJECTS_NO_MAIN)
	$(CC) $(CFLAGS) -I$(INCDIR) -o test_iso8583 tests/test_iso8583.c $(OBJECTS_NO_MAIN)
	@echo "Running ISO8583 tests..."
	./test_iso8583

test_flash: $(OBJECTS_NO_MAIN)
	$(CC) $(CFLAGS) -I$(INCDIR) -o test_flash tests/test_flash.c $(OBJECTS_NO_MAIN)
	@echo "Running Flash memory tests..."
	./test_flash

interactive: $(TARGET)
	@echo "Running interactive mode..."
	./$(TARGET) interactive

clean:
	rm -f $(OBJECTS) $(TARGET) test_luhn test_pan_masking test_fsm test_iso8583 test_flash
	@echo "Clean completed"

help:
	@echo "Available targets:"
	@echo "  all         			- Build the simulator (default)"
	@echo "  demo        			- Run demo mode"
	@echo "  test        			- Run test mode"
	@echo "  test_luhn        - Run Luhn test"
	@echo "  test_pan_masking - Run PAN mask test"
	@echo "  test_fsm         - Run FSM test"
	@echo "  test_iso8583     - Run ISO8583 test"
	@echo "  test_flash       - Run Flash memory test"
	@echo "  interactive 		  - Run interactive mode"
	@echo "  clean       		  - Remove build artifacts"
	@echo "  help        		  - Show this help message"

# Phony targets
.PHONY: all demo test test_luhn test_pan_masking test_fsm test_iso8583 test_flash interactive clean help
