
#-------------------------3333-------------------------------------
# ---------------- Compiler ----------------
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I./source/include -I./source/core -I./source/server

# ---------------- Directories ----------------
SRC_DIR = source/core
SERVER_DIR = source/server
TEST_DIR = source/tests
OBJ_DIR = build
BIN_DIR = bin

# Create directories if not exist
$(shell mkdir -p $(OBJ_DIR))
$(shell mkdir -p $(BIN_DIR))

# ---------------- Core source files ----------------
CORE_SRCS = \
    $(SRC_DIR)/config.cpp \
    $(SRC_DIR)/fs_io.cpp \
    $(SRC_DIR)/fs_format.cpp \
    $(SRC_DIR)/fs_load.cpp \
    $(SRC_DIR)/fs_init.cpp \
    $(SRC_DIR)/user_ops.cpp \
    $(SRC_DIR)/file_ops.cpp \
    $(SRC_DIR)/dir_ops.cpp \
    $(SRC_DIR)/dynamic_queue.cpp \
    $(SRC_DIR)/fifo_queue.cpp \
    $(SRC_DIR)/worker.cpp \
    $(SRC_DIR)/info_ops.cpp

CORE_OBJS = $(patsubst $(SRC_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(CORE_SRCS))

# ---------------- Server source files ----------------
SERVER_SRCS = \
    $(SERVER_DIR)/server.cpp \
    $(SERVER_DIR)/request_handler.cpp \
    $(SERVER_DIR)/json_parser.cpp \
    $(SERVER_DIR)/session_utils.cpp

SERVER_OBJS = $(patsubst $(SERVER_DIR)/%.cpp,$(OBJ_DIR)/%.o,$(SERVER_SRCS))

# ---------------- Test source files ----------------
CONFIG_TEST_SRC = $(TEST_DIR)/config_test.cpp
FS_FORMAT_TEST_SRC = $(TEST_DIR)/fs_format_test.cpp
FS_INIT_TEST_SRC = $(TEST_DIR)/fs_init_test.cpp
USER_OPS_TEST_SRC = $(TEST_DIR)/user_ops_test.cpp
FILE_OPS_TEST_SRC = $(TEST_DIR)/file_ops_test.cpp
DIR_OPS_TEST_SRC = $(TEST_DIR)/dir_ops_test.cpp
FIFO_QUEUE_TEST_SRC = $(TEST_DIR)/fifo_queue_test.cpp
INFO_OPS_TEST_SRC = $(TEST_DIR)/info_ops_test.cpp
SERVER_MAIN_SRC = $(TEST_DIR)/server_main.cpp
SERVER_INIT_TEST_SRC = $(TEST_DIR)/server_init_test.cpp

# ---------------- Test object files ----------------
CONFIG_TEST_OBJ = $(OBJ_DIR)/config_test.o
FS_FORMAT_TEST_OBJ = $(OBJ_DIR)/fs_format_test.o
FS_INIT_TEST_OBJ = $(OBJ_DIR)/fs_init_test.o
USER_OPS_TEST_OBJ = $(OBJ_DIR)/user_ops_test.o
FILE_OPS_TEST_OBJ = $(OBJ_DIR)/file_ops_test.o
DIR_OPS_TEST_OBJ = $(OBJ_DIR)/dir_ops_test.o
FIFO_QUEUE_TEST_OBJ = $(OBJ_DIR)/fifo_queue_test.o
INFO_OPS_TEST_OBJ = $(OBJ_DIR)/info_ops_test.o
SERVER_MAIN_OBJ = $(OBJ_DIR)/server_main.o
SERVER_INIT_TEST_OBJ = $(OBJ_DIR)/server_init_test.o

# ---------------- Default target ----------------
all: \
	$(BIN_DIR)/config_test \
	$(BIN_DIR)/fs_format_test \
	$(BIN_DIR)/fs_init_test \
	$(BIN_DIR)/user_ops_test \
	$(BIN_DIR)/file_ops_test \
	$(BIN_DIR)/dir_ops_test \
	$(BIN_DIR)/fifo_queue_test \
	$(BIN_DIR)/info_ops_test \
	$(BIN_DIR)/server_init_test \
	$(BIN_DIR)/server_main

# ---------------- Server target ----------------
server: $(BIN_DIR)/server_main

# ---------------- Server init test target ----------------
server-init: $(BIN_DIR)/server_init_test

# ---------------- Compile core objects ----------------
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# ---------------- Compile server objects ----------------
$(OBJ_DIR)/%.o: $(SERVER_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# ---------------- Compile test objects ----------------
$(OBJ_DIR)/%.o: $(TEST_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# ---------------- Link test binaries ----------------
$(BIN_DIR)/config_test: $(CORE_OBJS) $(CONFIG_TEST_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BIN_DIR)/fs_format_test: $(CORE_OBJS) $(FS_FORMAT_TEST_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BIN_DIR)/fs_init_test: $(CORE_OBJS) $(FS_INIT_TEST_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BIN_DIR)/user_ops_test: $(CORE_OBJS) $(USER_OPS_TEST_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BIN_DIR)/file_ops_test: $(CORE_OBJS) $(FILE_OPS_TEST_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BIN_DIR)/dir_ops_test: $(CORE_OBJS) $(DIR_OPS_TEST_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BIN_DIR)/fifo_queue_test: $(CORE_OBJS) $(FIFO_QUEUE_TEST_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BIN_DIR)/info_ops_test: $(CORE_OBJS) $(INFO_OPS_TEST_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

# ---------------- Link server init test binary ----------------
$(BIN_DIR)/server_init_test: $(CORE_OBJS) $(SERVER_INIT_TEST_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

# ---------------- Link server binary ----------------
$(BIN_DIR)/server_main: $(CORE_OBJS) $(SERVER_OBJS) $(SERVER_MAIN_OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@ -lpthread

# ---------------- Clean ----------------
clean:
	rm -rf $(OBJ_DIR)/*.o $(BIN_DIR)/*

# ---------------- Run server ----------------
run-server: $(BIN_DIR)/server_main
	./$(BIN_DIR)/server_main -c configs/studentid.uconf -o omni_files/studentid.omni -p 8081

# ---------------- Initialize file system ----------------
init-fs: $(BIN_DIR)/server_init_test
	./$(BIN_DIR)/server_init_test

# ---------------- Run all tests ----------------
test: all
	@echo "=== Running all tests ==="
	@for test in $(BIN_DIR)/*_test; do \
		if [ -f "$$test" ]; then \
			echo "Running $$test..."; \
			$$test; \
			echo ""; \
		fi \
	done

.PHONY: all clean server run-server test server-init init-fs


# make   make run-server   node proxy-server.js