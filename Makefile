MAKEFLAGS += -j$(shell nproc)
MAKEFLAGS += -s

CC := gcc
CFLAGS := -std=c23 -Wall -Werror -Wextra -pedantic
CPPFLAGS :=
DEPFLAGS := -MMD -MP

LD := gcc
LDFLAGS :=

AR := ar
ARFLAGS := rcs

CC_CMD = printf "CC %s\n" "$<"; $(CC) $(CPPFLAGS) $(CFLAGS) $(DEPFLAGS)
LD_CMD = printf "LD %s\n" "$@"; $(LD) $(LDFLAGS)
AR_CMD = printf "AR %s\n" "$@"; $(AR) $(ARFLAGS)

.SECONDARY:
.PHONY: setup all clean test

ENT_DIR := ent
MOD_DIR := mod
SRC_DIR := src

API_DIR := api
BIN_DIR := bin
OUT_DIR := out

DIST_DIR := dist

API_SRC := api.h
INTERNAL_H := internal.h

TEST_DIR := test

LIB_A := lib.a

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

TEST_SRCS := $(wildcard $(MOD_DIR)/*/$(TEST_DIR)/*.c)
TEST_OBJS := $(addprefix $(OUT_DIR)/,$(TEST_SRCS:.c=.o))
TEST_BINS := $(addprefix $(BIN_DIR)/$(TEST_DIR)/, \
	$(subst $(TEST_DIR)/,,$(subst $(MOD_DIR)/,,$(TEST_SRCS:.c=))))

MOD_LIBS := $(addprefix $(OUT_DIR)/$(MOD_DIR)/,$(addsuffix /$(LIB_A),$(MODS)))

DISTS := $(addprefix $(BIN_DIR)/$(DIST_DIR)/,$(ENTS))

CPPFLAGS += -I$(API_DIR)

all: setup $(DISTS) $(TEST_BINS)

setup: | $(API_GENS)

$(BIN_DIR)/$(DIST_DIR)/%: $(OUT_DIR)/$(ENT_DIR)/%.o $(MOD_OBJS) \
| $(BIN_DIR)/$(DIST_DIR)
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

$(foreach mod,$(MODS),$(eval \
	$(OUT_DIR)/$(MOD_DIR)/$(mod)/$(TEST_DIR)/%.o: \
	$(MOD_DIR)/$(mod)/$(TEST_DIR)/%.c \
	| $(OUT_DIR)/$(MOD_DIR)/$(mod)/$(TEST_DIR) ; \
		$$(CC_CMD) -c -o $$@ $$< \
))

$(foreach mod,$(MODS),$(eval \
	$(BIN_DIR)/$(TEST_DIR)/$(mod)/%: \
	$(OUT_DIR)/$(MOD_DIR)/$(mod)/$(TEST_DIR)/%.o \
	$(OUT_DIR)/$(MOD_DIR)/$(mod)/$(LIB_A) \
	| $(BIN_DIR)/$(TEST_DIR)/$(mod) ; \
		$$(LD_CMD) -o $$@ $$^ -lcriterion \
))

$(foreach mod,$(MODS),$(eval \
	$(OUT_DIR)/$(MOD_DIR)/$(mod)/$(LIB_A): \
	$(addprefix $(OUT_DIR)/,$(subst $(SRC_DIR)/,, \
	$(subst .c,.o,$(wildcard $(MOD_DIR)/$(mod)/$(SRC_DIR)/*.c)))) \
	| $(OUT_DIR)/$(MOD_DIR)/$(mod) ; \
		$$(AR_CMD) $$@ $$^ \
))

OUT_DIRS := $(patsubst %/,%,$(sort $(dir \
	$(ENT_OBJS) $(ENT_DEPS) \
	$(MOD_OBJS) $(MOD_DEPS) \
	$(DISTS) \
	$(API_GENS) \
	$(TEST_OBJS) \
	$(TEST_BINS) \
	$(MOD_LIBS) \
)))

$(OUT_DIRS):
	mkdir -p $@

clean:
	$(RM) -r $(BIN_DIR) $(OUT_DIR) $(API_DIR)

test: setup $(TEST_BINS)
	$(TEST_BINS)

-include $(ENT_DEPS)
-include $(MOD_DEPS)
