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

INCLUDE_DIR := include
PUBLIC_DIR := $(INCLUDE_DIR)/public
PRIVATE_DIR := $(INCLUDE_DIR)/private

ENT_DIR := ent
SRC_DIR := src
LIB_DIR := lib

LIB_DIRS := $(wildcard $(LIB_DIR)/*)

ENTS := $(wildcard $(ENT_DIR)/*.c)
LIBS := $(subst $(LIB_DIR)/,,$(LIB_DIRS))
BINS := $(patsubst $(ENT_DIR)/%.c,$(BUILD_DIR)/%,$(ENTS))

OBJS := $(foreach lib,$(LIBS),$(LIB_DIR)/$(lib)/$(BUILD_DIR)/$(lib).o)
DEPS := $(OBJS:.o=.d)

BUILD_DIRS := $(foreach lib,$(LIBS),$(LIB_DIR)/$(lib)/$(BUILD_DIR))

ENT_DEPS := $(patsubst $(ENT_DIR)/%.c,$(BUILD_DIR)/%.d,$(ENTS))

CPPFLAGS += $(patsubst %,-I%/$(PUBLIC_DIR),$(LIB_DIRS))

all: $(BINS)

$(BUILD_DIR)/%: $(BUILD_DIR)/%.o $(OBJS) | $(BUILD_DIR)
	$(LD_CMD) $^ -o $@

$(BUILD_DIR)/%.o: $(ENT_DIR)/%.c | $(BUILD_DIR)
	$(CC_CMD) -MF $(BUILD_DIR)/$*.d -c -o $@ $<

define OBJ-RULE
$(LIB_DIR)/$(1)/$(BUILD_DIR)/$(1).o: \
$(LIB_DIR)/$(1)/$(SRC_DIR)/$(1).c | $(LIB_DIR)/$(1)/$(BUILD_DIR)
	$$(CC_CMD) -MF $(LIB_DIR)/$(1)/$(BUILD_DIR)/$(1).d -c -o $$@ $$< \
	-I$(LIB_DIR)/$(1)/$(PRIVATE_DIR)
endef

$(foreach lib,$(LIBS),$(eval $(call OBJ-RULE,$(lib))))

$(BUILD_DIR) $(BUILD_DIRS):
	mkdir -p $@

clean:
	$(RM) -r $(BUILD_DIR)
	$(RM) -r $(foreach lib,$(LIBS),lib/$(lib)/build)

-include $(ENT_DEPS)
-include $(DEPS)
