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

ENT_DIR := ent
MOD_DIR := mod
SRC_DIR := src

API_DIR := api
BIN_DIR := bin
OUT_DIR := out

INTERNAL_H := internal.h

ENTS := $(basename $(notdir $(wildcard $(ENT_DIR)/*.c)))
MODS := $(subst $(MOD_DIR)/,,$(wildcard $(MOD_DIR)/*))

ENT_SRCS := $(addprefix $(ENT_DIR)/,$(addsuffix .c,$(ENTS)))
ENT_OBJS := $(addprefix $(OUT_DIR)/,$(ENT_SRCS:.c=.o))
ENT_DEPS := $(ENT_OBJS:.o=.d)

MOD_SRCS := $(wildcard $(MOD_DIR)/*/$(SRC_DIR)/*.c)
MOD_OBJS := $(addprefix $(OUT_DIR)/,$(subst $(SRC_DIR)/,,$(MOD_SRCS:.c=.o)))
MOD_DEPS := $(MOD_OBJS:.o=.d)

OBJS := $(ENT_OBJS) $(MOD_OBJS)
DEPS := $(ENT_DEPS) $(MOD_DEPS)
BINS := $(addprefix $(BIN_DIR)/,$(ENTS))

CPPFLAGS += -I$(API_DIR)

all: $(BINS)

$(BIN_DIR)/%: $(OUT_DIR)/$(ENT_DIR)/%.o $(MOD_OBJS) | $(BIN_DIR)
	$(LD_CMD) -o $@ $^

$(OUT_DIR)/$(ENT_DIR)/%.o: $(ENT_DIR)/%.c | $(OUT_DIR)/$(ENT_DIR)
	$(CC_CMD) -c -o $@ $<

define MODULE_RULES # args: mod

$(OUT_DIR)/$(MOD_DIR)/$(1)/%.o: $(MOD_DIR)/$(1)/$(SRC_DIR)/%.c \
| $(OUT_DIR)/$(MOD_DIR)/$(1)
	$$(CC_CMD) -c -o $$@ $$< \
	-include $(MOD_DIR)/$(1)/$(SRC_DIR)/$(INTERNAL_H)
endef

$(foreach mod,$(MODS),$(eval $(call MODULE_RULES,$(mod))))

OUT_DIRS := $(patsubst %/,%,$(sort $(dir \
	$(OBJS) $(DEPS) $(BINS) \
)))

$(OUT_DIRS):
	mkdir -p $@

clean:
	$(RM) -r $(BIN_DIR) $(OUT_DIR)

-include $(DEPS)
