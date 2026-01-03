MAKEFLAGS += -j$(shell nproc)
MAKEFLAGS += -s

SHELL := /bin/bash

CC := gcc
CFLAGS := -std=c23 -Wall -Werror -Wextra -pedantic
CPPFLAGS :=
DEPFLAGS := -MMD -MP

LD := gcc
LDFLAGS :=

CC_CMD = printf "CC %s\n" "$<"; $(CC) $(CPPFLAGS) $(CFLAGS) $(DEPFLAGS)
LD_CMD = printf "LD %s\n" "$@"; $(LD) $(LDFLAGS)

.SECONDARY:
.PHONY: all clean test

API_DIR := api
INT_DIR := int
ENT_DIR := ent
MOD_DIR := mod

BIN_DIR := bin
DST_DIR := dst
OUT_DIR := out

TST_DIR := tst
REF_DIR := ref

ENTS := $(basename $(notdir $(wildcard $(ENT_DIR)/*.c)))
MODS := $(subst $(MOD_DIR)/,,$(wildcard $(MOD_DIR)/*))
TSTS := $(patsubst %/,%,$(subst $(TST_DIR)/,,$(wildcard $(TST_DIR)/*/)))

ENT_SRCS := $(addprefix $(ENT_DIR)/,$(addsuffix .c,$(ENTS)))
ENT_OBJS := $(addprefix $(OUT_DIR)/,$(ENT_SRCS:.c=.o))
ENT_DEPS := $(ENT_OBJS:.o=.d)
ENT_BINS := $(addprefix $(BIN_DIR)/$(DST_DIR)/,$(ENTS))

MOD_SRCS := $(wildcard $(MOD_DIR)/*/*.c)
MOD_OBJS := $(addprefix $(OUT_DIR)/,$(MOD_SRCS:.c=.o))
MOD_DEPS := $(MOD_OBJS:.o=.d)

TST_SRCS := $(wildcard $(TST_DIR)/*.c)
TST_OBJS := $(addprefix $(OUT_DIR)/,$(TST_SRCS:.c=.o))
TST_DEPS := $(TST_OBJS:.o=.d)
TST_BINS := $(addprefix $(BIN_DIR)/$(TST_DIR)/,$(TSTS))

OBJS := $(ENT_OBJS) $(TST_OBJS) $(MOD_OBJS)
DEPS := $(ENT_DEPS) $(TST_DEPS) $(MOD_DEPS)
BINS := $(ENT_BINS) $(TST_BINS)

CPPFLAGS += -I$(API_DIR) -I$(INT_DIR)

all: $(BINS)

$(BIN_DIR)/$(DST_DIR)/%: $(OUT_DIR)/$(ENT_DIR)/%.o $(MOD_OBJS) \
| $(BIN_DIR)/$(DST_DIR)
	$(LD_CMD) -o $@ $^

$(BIN_DIR)/$(TST_DIR)/%: $(OUT_DIR)/$(TST_DIR)/%.o $(MOD_OBJS) \
| $(BIN_DIR)/$(TST_DIR)
	$(LD_CMD) -o $@ $^

$(OUT_DIR)/$(ENT_DIR)/%.o: $(ENT_DIR)/%.c | $(OUT_DIR)/$(ENT_DIR)
	$(CC_CMD) -c -o $@ $<

$(OUT_DIR)/$(TST_DIR)/%.o: $(TST_DIR)/%.c | $(OUT_DIR)/$(TST_DIR)
	$(CC_CMD) -c -o $@ $<

$(foreach mod_path,$(addprefix $(MOD_DIR)/,$(MODS)),$(eval \
	$(OUT_DIR)/$(mod_path)/%.o: $(mod_path)/%.c \
	| $(OUT_DIR)/$(mod_path) ; \
		$$(CC_CMD) -c -o $$@ $$< \
))

OUT_DIRS := $(patsubst %/,%,$(sort $(dir \
	$(OBJS) $(DEPS) $(BINS) \
)))

$(OUT_DIRS):
	mkdir -p $@

clean:
	$(RM) -r $(BIN_DIR) $(OUT_DIR)

test: $(TST_BINS)
	for bin in $(TSTS); do for arpl in $(TST_DIR)/$$bin/*.arpl; do \
		test=$$(basename $$arpl .arpl); \
		if ! diff <($(BIN_DIR)/$(TST_DIR)/$$bin $$arpl) \
			$(TST_DIR)/$$bin/$$test.ref; then \
			echo "FAILED: $$bin $$test"; \
			exit 1; \
		fi; \
	done; done

-include $(DEPS)
