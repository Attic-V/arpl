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

API_DIR := api
INT_DIR := int
SRC_DIR := src

OUT_DIR := out

ENTS := $(wildcard $(ENT_DIR)/*.c)
MODS := $(subst $(MOD_DIR)/,,$(wildcard $(MOD_DIR)/*))

BINS := $(patsubst $(ENT_DIR)/%.c,$(OUT_DIR)/%,$(ENTS))

SRCS := $(wildcard $(MOD_DIR)/*/$(SRC_DIR)/*.c)
OBJS := $(addprefix $(OUT_DIR)/,$(subst $(SRC_DIR)/,,$(SRCS:.c=.o)))
DEPS := $(OBJS:.o=.d)

MOD_OUT_DIRS := $(foreach mod,$(MODS),$(OUT_DIR)/$(MOD_DIR)/$(mod))

ENT_DEPS := $(patsubst $(ENT_DIR)/%.c,$(OUT_DIR)/$(ENT_DIR)/%.d,$(ENTS))

OUT_DIRS := $(patsubst %/,%,$(sort $(dir $(OBJS) $(BINS) $(ENT_DEPS))))

CPPFLAGS += $(patsubst %,-I$(MOD_DIR)/%/$(API_DIR),$(MODS))

all: $(BINS)

$(OUT_DIR)/%: $(OUT_DIR)/$(ENT_DIR)/%.o $(OBJS) | $(OUT_DIR)
	$(LD_CMD) $^ -o $@

$(OUT_DIR)/$(ENT_DIR)/%.o: $(ENT_DIR)/%.c | $(OUT_DIR)/$(ENT_DIR)
	$(CC_CMD) -c -o $@ $<

$(foreach mod,$(MODS),$(eval \
	$(OUT_DIR)/$(MOD_DIR)/$(mod)/%.o: \
	$(MOD_DIR)/$(mod)/$(SRC_DIR)/%.c | $(OUT_DIR)/$(MOD_DIR)/$(mod) ; \
		$$(CC_CMD) -c -o $$@ $$< -I$(MOD_DIR)/$(mod)/$(INT_DIR) \
))

$(OUT_DIRS):
	mkdir -p $@

clean:
	$(RM) -r $(OUT_DIR)

-include $(ENT_DEPS)
-include $(DEPS)
