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
.PHONY: setup all clean

ENT_DIR := ent
MOD_DIR := mod
SRC_DIR := src

API_DIR := api
BIN_DIR := bin
OUT_DIR := out

API_SRC := api.h
INTERNAL_H := internal.h

ENTS := $(basename $(notdir $(wildcard $(ENT_DIR)/*.c)))
MODS := $(subst $(MOD_DIR)/,,$(wildcard $(MOD_DIR)/*))

ENT_SRCS := $(addprefix $(ENT_DIR)/,$(addsuffix .c,$(ENTS)))
ENT_OBJS := $(addprefix $(OUT_DIR)/,$(ENT_SRCS:.c=.o))
ENT_DEPS := $(ENT_OBJS:.o=.d)

MOD_SRCS := $(wildcard $(MOD_DIR)/*/$(SRC_DIR)/*.c)
MOD_OBJS := $(addprefix $(OUT_DIR)/,$(subst $(SRC_DIR)/,,$(MOD_SRCS:.c=.o)))
MOD_DEPS := $(MOD_OBJS:.o=.d)

API_SRCS := $(wildcard $(MOD_DIR)/*/$(API_SRC))
API_GENS := $(patsubst $(MOD_DIR)/%/$(API_SRC),$(API_DIR)/%.h,$(API_SRCS))

BINS := $(addprefix $(BIN_DIR)/,$(ENTS))

CPPFLAGS += -I$(API_DIR)

all: setup $(BINS)

setup: | $(API_GENS)

$(BIN_DIR)/%: $(OUT_DIR)/$(ENT_DIR)/%.o $(MOD_OBJS) | $(BIN_DIR)
	$(LD_CMD) -o $@ $^

$(OUT_DIR)/$(ENT_DIR)/%.o: $(ENT_DIR)/%.c | $(OUT_DIR)/$(ENT_DIR)
	$(CC_CMD) -c -o $@ $<

$(foreach mod,$(MODS),$(eval \
	$(OUT_DIR)/$(MOD_DIR)/$(mod)/%.o: $(MOD_DIR)/$(mod)/$(SRC_DIR)/%.c \
	| $(OUT_DIR)/$(MOD_DIR)/$(mod) ; \
		$$(CC_CMD) -c -o $$@ $$< \
		-include $(MOD_DIR)/$(mod)/$(SRC_DIR)/$(INTERNAL_H) \
))

$(API_DIR)/%.h: $(MOD_DIR)/%/$(API_SRC) | $(API_DIR)
	cp $< $@

OUT_DIRS := $(patsubst %/,%,$(sort $(dir \
	$(ENT_OBJS) $(ENT_DEPS) \
	$(MOD_OBJS) $(MOD_DEPS) \
	$(BINS) \
	$(API_GENS) \
)))

$(OUT_DIRS):
	mkdir -p $@

clean:
	$(RM) -r $(BIN_DIR) $(OUT_DIR) $(API_DIR)

-include $(ENT_DEPS)
-include $(MOD_DEPS)
