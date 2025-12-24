MAKEFLAGS += -j$(shell nproc)
MAKEFLAGS += -s

CC := gcc
CFLAGS := -std=c23 -Wall -Werror -Wextra -pedantic
CPPFLAGS :=
DEPFLAGS := -MMD -MP

LD := gcc
LDFLAGS :=

CC_CMD = printf "CC %s\n" "$<"; $(CC) $(CPPFLAGS) $(CFLAGS) $(DEPFLAGS)
LD_CMD = printf "LD %s\n" "$@"; $(LD) $(LDFLAGS)

.SECONDARY:
.PHONY: all clean

BUILD_DIR := build
BUILD_LIB_DIR := $(BUILD_DIR)/lib

INCLUDE_DIR := include
PUBLIC_DIR := $(INCLUDE_DIR)/public
PRIVATE_DIR := $(INCLUDE_DIR)/private

ENT_DIR := ent
SRC_DIR := src
LIB_DIR := lib
OBJ_DIR := $(BUILD_DIR)/obj
DEP_DIR := $(BUILD_DIR)/dep
BIN_DIR := $(BUILD_DIR)/bin

ENT_OBJ_DIR := $(OBJ_DIR)/$(ENT_DIR)
ENT_DEP_DIR := $(DEP_DIR)/$(ENT_DIR)

ENTS := $(wildcard $(ENT_DIR)/*.c)
LIBS := $(wildcard $(LIB_DIR)/*)
BINS := $(patsubst $(ENT_DIR)/%.c,$(BIN_DIR)/%,$(ENTS))
OBJS := $(patsubst $(LIB_DIR)/%,$(OBJ_DIR)/%.o,$(LIBS))

ENT_DEPS := $(patsubst $(ENT_DIR)/%.c,$(ENT_DEP_DIR)/%.d,$(ENTS))
LIB_DEPS := $(patsubst $(LIB_DIR)/%,$(DEP_DIR)/%.d,$(LIBS))

CPPFLAGS += $(patsubst %,-I%/$(PUBLIC_DIR),$(LIBS))

all: $(BINS)

$(BIN_DIR)/%: $(ENT_OBJ_DIR)/%.o $(OBJS) | $(BIN_DIR)
	$(LD_CMD) $^ -o $@

$(ENT_OBJ_DIR)/%.o: $(ENT_DIR)/%.c | $(ENT_OBJ_DIR) $(ENT_DEP_DIR)
	$(CC_CMD) -MF $(ENT_DEP_DIR)/$*.d -c -o $@ $<

$(OBJ_DIR)/%.o: $(LIB_DIR)/%/$(SRC_DIR)/*.c | $(OBJ_DIR) $(DEP_DIR)
	$(CC_CMD) -MF $(DEP_DIR)/$*.d -c -o $@ $< -I$(LIB_DIR)/$*/$(PRIVATE_DIR)

$(BUILD_DIR) $(OBJ_DIR) $(DEP_DIR) $(BIN_DIR) \
$(BUILD_LIB_DIR) $(ENT_OBJ_DIR) $(ENT_DEP_DIR):
	mkdir -p $@

clean:
	$(RM) -r $(BUILD_DIR)

-include $(ENT_DEPS)
-include $(LIB_DEPS)
