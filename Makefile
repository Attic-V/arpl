MAKEFLAGS += -j$(shell nproc)

CC := gcc
CFLAGS := -std=c23 -Wall -Werror -Wextra -pedantic
CPPFLAGS := -MMD -MP -Iinclude
LD := gcc
LDFLAGS :=

.SECONDARY:
.PHONY: all info clean

APP_DIR := app
APP_DIR_APPS := $(wildcard $(APP_DIR)/*)

SRC_DIR := src
SRC_DIR_SRC_DIRS := $(wildcard $(SRC_DIR)/*)

BUILD_DIR := build
BUILD_BIN_DIR := $(BUILD_DIR)/bin
BUILD_BIN_DIR_BINS := \
	$(patsubst $(APP_DIR)/%.c,$(BUILD_BIN_DIR)/%,$(APP_DIR_APPS))
BUILD_OBJ_DIR := $(BUILD_DIR)/obj
BUILD_OBJ_APP_DIR := $(BUILD_OBJ_DIR)/app
BUILD_DEP_DIR := $(BUILD_DIR)/dep
BUILD_DEP_APP_DIR := $(BUILD_DEP_DIR)/app
BUILD_OBJ_DIR_OBJS := \
	$(patsubst $(SRC_DIR)/%,$(BUILD_OBJ_DIR)/%.o,$(SRC_DIR_SRC_DIRS))
BUILD_DEP_DIR_DEPS := \
	$(patsubst $(SRC_DIR)/%,$(BUILD_DEP_DIR)/%.d,$(SRC_DIR_SRC_DIRS))

all: info $(BUILD_BIN_DIR_BINS)

info:
	@echo "[INFO] building with \
	$(patsubst -j%,%,$(filter -j%,$(MAKEFLAGS))) jobs"

$(BUILD_BIN_DIR)/%: \
	$(BUILD_OBJ_DIR_OBJS) $(BUILD_OBJ_APP_DIR)/%.o | $(BUILD_BIN_DIR)
	@echo "[LD] $@"
	@$(LD) $(CFLAGS) $(LDFLAGS) $^ -o $@

$(BUILD_OBJ_APP_DIR)/%.o: \
	$(APP_DIR)/%.c | $(BUILD_OBJ_APP_DIR) $(BUILD_DEP_APP_DIR)
	@echo "[CC] $<"
	@$(CC) $(CPPFLAGS) $(CFLAGS) -MF $(BUILD_DEP_APP_DIR)/$*.d -c -o $@ $<

$(BUILD_OBJ_DIR)/%.o: $(SRC_DIR)/%/*.c | $(BUILD_OBJ_DIR) $(BUILD_DEP_DIR)
	@echo "[CC] $<"
	@$(CC) $(CPPFLAGS) $(CFLAGS) -MF $(BUILD_DEP_DIR)/$*.d -c -o $@ $<

$(BUILD_DIR) $(BUILD_OBJ_DIR) $(BUILD_DEP_DIR) \
$(BUILD_OBJ_APP_DIR) $(BUILD_DEP_APP_DIR) $(BUILD_BIN_DIR):
	@echo "[MKDIR] $@"
	@mkdir -p $@

clean:
	@echo "[RM] build artifacts"
	@$(RM) -r $(BUILD_DIR)

-include $(BUILD_DEP_DIR_DEPS)

