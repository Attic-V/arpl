MAKEFLAGS += -j$(shell nproc)
MAKEFLAGS += -s

CC := gcc
CFLAGS := -std=c23 -Wall -Werror -Wextra -pedantic
CPPFLAGS := -MMD -MP -Iinclude
LD := gcc
LDFLAGS :=
AR := ar
ARFLAGS := rcs

CC_CMD = printf "CC %s\n" "$<"; $(CC) $(CPPFLAGS) $(CFLAGS)
LD_CMD = printf "LD %s\n" "$@"; $(LD) $(LDFLAGS)
AR_CMD = printf "AR %s\n" "$@"; $(AR) $(ARFLAGS)

.SECONDARY:
.PHONY: all clean

APP_DIR := app
APP_DIR_APPS := $(wildcard $(APP_DIR)/*.c)

LIB_DIR := lib
LIB_DIR_LIB_DIRS := $(wildcard $(LIB_DIR)/*)

BUILD_DIR := build
BUILD_BIN_DIR := $(BUILD_DIR)/bin
BUILD_BIN_DIR_BINS := \
	$(patsubst $(APP_DIR)/%.c,$(BUILD_BIN_DIR)/%,$(APP_DIR_APPS))
BUILD_OBJ_DIR := $(BUILD_DIR)/obj
BUILD_OBJ_APP_DIR := $(BUILD_OBJ_DIR)/app
BUILD_DEP_DIR := $(BUILD_DIR)/dep
BUILD_DEP_APP_DIR := $(BUILD_DEP_DIR)/app
BUILD_OBJ_DIR_OBJS := \
	$(patsubst $(LIB_DIR)/%,$(BUILD_OBJ_DIR)/%.o,$(LIB_DIR_LIB_DIRS))
BUILD_DEP_DIR_DEPS := \
	$(patsubst $(LIB_DIR)/%,$(BUILD_DEP_DIR)/%.d,$(LIB_DIR_LIB_DIRS))
BUILD_DEP_APP_DIR_DEPS := \
	$(patsubst $(APP_DIR)/%.c,$(BUILD_DEP_APP_DIR)/%.d,$(APP_DIR_APPS))
BUILD_LIB_DIR := $(BUILD_DIR)/lib
BUILD_LIB_DIR_LIBS := \
	$(patsubst $(LIB_DIR)/%,$(BUILD_LIB_DIR)/%.a,$(LIB_DIR_LIB_DIRS))

all: $(BUILD_BIN_DIR_BINS)

$(BUILD_BIN_DIR)/%: \
	$(BUILD_OBJ_APP_DIR)/%.o $(BUILD_LIB_DIR_LIBS) | $(BUILD_BIN_DIR)
	$(LD_CMD) $^ -o $@

$(BUILD_OBJ_APP_DIR)/%.o: \
	$(APP_DIR)/%.c | $(BUILD_OBJ_APP_DIR) $(BUILD_DEP_APP_DIR)
	$(CC_CMD) -MF $(BUILD_DEP_APP_DIR)/$*.d -c -o $@ $<

$(BUILD_LIB_DIR)/%.a: $(BUILD_OBJ_DIR)/%.o | $(BUILD_LIB_DIR)
	$(AR_CMD) $@ $^

$(BUILD_OBJ_DIR)/%.o: $(LIB_DIR)/%/*.c | $(BUILD_OBJ_DIR) $(BUILD_DEP_DIR)
	$(CC_CMD) -MF $(BUILD_DEP_DIR)/$*.d -c -o $@ $<

$(BUILD_DIR) $(BUILD_OBJ_DIR) $(BUILD_DEP_DIR) $(BUILD_LIB_DIR) \
$(BUILD_OBJ_APP_DIR) $(BUILD_DEP_APP_DIR) $(BUILD_BIN_DIR):
	mkdir -p $@

clean:
	$(RM) -r $(BUILD_DIR)

-include $(BUILD_DEP_DIR_DEPS)
-include $(BUILD_DEP_APP_DIR_DEPS)

