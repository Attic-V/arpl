.PHONY: all clean

APP_DIR := app
APP_DIR_APPS := $(wildcard $(APP_DIR)/*)

SRC_DIR := src
SRC_MOD_DIR := $(SRC_DIR)/modules
SRC_MOD_DIR_MOD_DIRS := $(wildcard $(SRC_MOD_DIR)/*)

BUILD_DIR := build
BUILD_BIN_DIR := $(BUILD_DIR)/bin
BUILD_BIN_DIR_BINS := \
	$(patsubst $(APP_DIR)/%.c,$(BUILD_BIN_DIR)/%,$(APP_DIR_APPS))
BUILD_OBJ_DIR := $(BUILD_DIR)/obj
BUILD_OBJ_APP_DIR := $(BUILD_OBJ_DIR)/app
BUILD_DEP_DIR := $(BUILD_DIR)/dep
BUILD_DEP_APP_DIR := $(BUILD_DEP_DIR)/app
BUILD_OBJ_DIR_OBJS := \
	$(patsubst $(SRC_MOD_DIR)/%,$(BUILD_OBJ_DIR)/%.o,$(SRC_MOD_DIR_MOD_DIRS))
BUILD_DEP_DIR_DEPS := \
	$(patsubst $(SRC_MOD_DIR)/%,$(BUILD_DEP_DIR)/%.d,$(SRC_MOD_DIR_MOD_DIRS))

CC := gcc
CFLAGS := -std=c23 -Wall -Werror -Wextra -pedantic
CPPFLAGS := -MMD -MP -Iinclude
LDFLAGS :=

all: $(BUILD_BIN_DIR_BINS)

$(BUILD_BIN_DIR)/%: \
	$(BUILD_OBJ_DIR_OBJS) $(BUILD_OBJ_APP_DIR)/%.o | $(BUILD_BIN_DIR)
	@echo "linking '$*'"
	@$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@

$(BUILD_OBJ_APP_DIR)/%.o: \
	$(APP_DIR)/%.c | $(BUILD_OBJ_APP_DIR) $(BUILD_DEP_APP_DIR)
	@echo "compiling entry point '$*'"
	@$(CC) $(CPPFLAGS) $(CFLAGS) -MF $(BUILD_DEP_APP_DIR)/$*.d -c -o $@ $<

$(BUILD_OBJ_DIR)/%.o: $(SRC_MOD_DIR)/%/*.c | $(BUILD_OBJ_DIR) $(BUILD_DEP_DIR)
	@echo "compiling '$*'"
	@$(CC) $(CPPFLAGS) $(CFLAGS) -MF $(BUILD_DEP_DIR)/$*.d -c -o $@ $<

$(BUILD_DIR) $(BUILD_OBJ_DIR) $(BUILD_DEP_DIR) \
$(BUILD_OBJ_APP_DIR) $(BUILD_DEP_APP_DIR) $(BUILD_BIN_DIR):
	@echo "creating directory '$@'"
	@mkdir -p $@

clean:
	@$(RM) -rv $(BUILD_DIR)

-include $(BUILD_DEP_DIR_DEPS)

