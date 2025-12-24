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

OUT_DIR := out

INCLUDE_DIR := include
PUBLIC_DIR := $(INCLUDE_DIR)/public
PRIVATE_DIR := $(INCLUDE_DIR)/private

ENT_DIR := ent
SRC_DIR := src
LIB_DIR := lib

LIB_DIRS := $(wildcard $(LIB_DIR)/*)

ENTS := $(wildcard $(ENT_DIR)/*.c)
LIBS := $(subst $(LIB_DIR)/,,$(LIB_DIRS))
BINS := $(patsubst $(ENT_DIR)/%.c,$(OUT_DIR)/%,$(ENTS))

OBJS := $(foreach lib,$(LIBS),$(LIB_DIR)/$(lib)/$(OUT_DIR)/$(lib).o)
DEPS := $(OBJS:.o=.d)

OUT_DIRS := $(foreach lib,$(LIBS),$(LIB_DIR)/$(lib)/$(OUT_DIR))

ENT_DEPS := $(patsubst $(ENT_DIR)/%.c,$(OUT_DIR)/%.d,$(ENTS))

CPPFLAGS += $(patsubst %,-I%/$(PUBLIC_DIR),$(LIB_DIRS))

all: $(BINS)

$(OUT_DIR)/%: $(OUT_DIR)/%.o $(OBJS) | $(OUT_DIR)
	$(LD_CMD) $^ -o $@

$(OUT_DIR)/%.o: $(ENT_DIR)/%.c | $(OUT_DIR)
	$(CC_CMD) -MF $(OUT_DIR)/$*.d -c -o $@ $<

define OBJ-RULE
$(LIB_DIR)/$(1)/$(OUT_DIR)/$(1).o: \
$(LIB_DIR)/$(1)/$(SRC_DIR)/$(1).c | $(LIB_DIR)/$(1)/$(OUT_DIR)
	$$(CC_CMD) -MF $(LIB_DIR)/$(1)/$(OUT_DIR)/$(1).d -c -o $$@ $$< \
	-I$(LIB_DIR)/$(1)/$(PRIVATE_DIR)
endef

$(foreach lib,$(LIBS),$(eval $(call OBJ-RULE,$(lib))))

$(OUT_DIR) $(OUT_DIRS):
	mkdir -p $@

clean:
	$(RM) -r $(OUT_DIR)
	$(RM) -r $(foreach lib,$(LIBS),$(LIB_DIR)/$(lib)/$(OUT_DIR))

-include $(ENT_DEPS)
-include $(DEPS)
