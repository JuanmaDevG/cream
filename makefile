.PHONY: clean

CC:=gcc
TEST_DIR:=test
EXEC_DIR:=build
TEST_CASES:=booleans datavecs keyword_hosts subcommands mixed
FLAGS:=-g -Wall

DIRS:= $(addprefix $(TEST_DIR)/, $(TEST_CASES))
SOURCES:= $(wildcard $(addsuffix /*.c, $(DIRS)))
TESTS:= $(patsubst $(TEST_DIR)/%, $(EXEC_DIR)/%, $(SOURCES:.c=))

all: $(EXEC_DIR) $(TESTS)

$(EXEC_DIR):
	@mkdir -p $(addprefix $(EXEC_DIR)/, $(TEST_CASES))

$(EXEC_DIR)/%: $(TEST_DIR)/%.c
	$(CC) $(FLAGS) -I . $< -o $@

clean:
	rm -rf $(EXEC_DIR)
