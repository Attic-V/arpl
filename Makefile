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

API_DIR := api
INT_DIR := int

ENT_DIR := ent
SRC_DIR := src
MOD_DIR := mod

MOD_DIRS := $(wildcard $(MOD_DIR)/*)

ENTS := $(wildcard $(ENT_DIR)/*.c)
MODS := $(subst $(MOD_DIR)/,,$(MOD_DIRS))
BINS := $(patsubst $(ENT_DIR)/%.c,$(OUT_DIR)/%,$(ENTS))

SRCS := $(wildcard $(MOD_DIR)/*/$(SRC_DIR)/*.c)
OBJS := $(subst $(SRC_DIR),$(OUT_DIR),$(SRCS:.c=.o))
DEPS := $(OBJS:.o=.d)

OUT_DIRS := $(foreach mod,$(MODS),$(MOD_DIR)/$(mod)/$(OUT_DIR))

ENT_DEPS := $(patsubst $(ENT_DIR)/%.c,$(OUT_DIR)/$(ENT_DIR)/%.d,$(ENTS))

CPPFLAGS += $(patsubst %,-I%/$(API_DIR),$(MOD_DIRS))

all: $(BINS)

$(OUT_DIR)/%: $(OUT_DIR)/$(ENT_DIR)/%.o $(OBJS) | $(OUT_DIR)
	$(LD_CMD) $^ -o $@

$(OUT_DIR)/$(ENT_DIR)/%.o: $(ENT_DIR)/%.c | $(OUT_DIR)/$(ENT_DIR)
	$(CC_CMD) -c -o $@ $<

define OBJ-RULE
$(MOD_DIR)/$(1)/$(OUT_DIR)/%.o: \
$(MOD_DIR)/$(1)/$(SRC_DIR)/%.c | $(MOD_DIR)/$(1)/$(OUT_DIR)
	$$(CC_CMD) -MF $(MOD_DIR)/$(1)/$(OUT_DIR)/$$*.d -c -o $$@ $$< \
	-I$(MOD_DIR)/$(1)/$(INT_DIR)
endef

$(foreach mod,$(MODS),$(eval $(call OBJ-RULE,$(mod))))

$(OUT_DIR) $(OUT_DIRS) $(OUT_DIR)/$(ENT_DIR):
	mkdir -p $@

clean:
	$(RM) -r $(OUT_DIR)
	$(RM) -r $(foreach mod,$(MODS),$(MOD_DIR)/$(mod)/$(OUT_DIR))

-include $(ENT_DEPS)
-include $(DEPS)
