.PHONY: all clean

SRC_DIR := src
SRC_MOD_DIR := $(SRC_DIR)/modules
SRC_MOD_DIR_MOD_DIRS := $(wildcard $(SRC_MOD_DIR)/*)

BUILD_DIR := build
BUILD_OBJ_DIR := $(BUILD_DIR)/obj
BUILD_DEP_DIR := $(BUILD_DIR)/dep
BUILD_OBJ_DIR_OBJS := \
	$(patsubst $(SRC_MOD_DIR)/%,$(BUILD_OBJ_DIR)/%.o,$(SRC_MOD_DIR_MOD_DIRS))
BUILD_DEP_DIR_DEPS := \
	$(patsubst $(SRC_MOD_DIR)/%,$(BUILD_DEP_DIR)/%.d,$(SRC_MOD_DIR_MOD_DIRS))

TARGET := arpl
MAIN := main

CC := gcc
CFLAGS := -std=c23 -Wall -Werror -Wextra -pedantic
CPPFLAGS := -MMD -MP -Iinclude
LDFLAGS :=

all: $(BUILD_DIR)/$(TARGET)

$(BUILD_DIR)/$(TARGET): \
	$(BUILD_OBJ_DIR_OBJS) $(BUILD_OBJ_DIR)/$(MAIN).o | $(BUILD_DIR)
	@echo "linking objects"
	@$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@

$(BUILD_OBJ_DIR)/%.o: $(SRC_MOD_DIR)/%/*.c | $(BUILD_OBJ_DIR) $(BUILD_DEP_DIR)
	@echo "compiling '$*'"
	@$(CC) $(CPPFLAGS) $(CFLAGS) -MF $(BUILD_DEP_DIR)/$*.d -c -o $@ $<

$(BUILD_OBJ_DIR)/$(MAIN).o: \
	$(SRC_DIR)/$(MAIN).c | $(BUILD_OBJ_DIR) $(BUILD_DEP_DIR)
	@echo "compiling '$(MAIN).c'"
	@$(CC) $(CPPFLAGS) $(CFLAGS) -MF $(BUILD_DEP_DIR)/$(MAIN).d -c -o $@ $<

$(BUILD_DIR) $(BUILD_OBJ_DIR) $(BUILD_DEP_DIR):
	@echo "creating directory '$@'"
	@mkdir -p $@

clean:
	@$(RM) -rv $(BUILD_DIR)

-include $(BUILD_DEP_DIR_DEPS)

