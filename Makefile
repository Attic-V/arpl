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
.PHONY: all clean apis test docs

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

DOCS_DIR := docs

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
TEST_DEPS := $(TEST_OBJS:.o=.d)
TEST_BINS := $(addprefix $(BIN_DIR)/$(TEST_DIR)/,$(MODS))

MOD_LIBS := $(addprefix $(OUT_DIR)/$(MOD_DIR)/,$(addsuffix /$(LIB_A),$(MODS)))

DISTS := $(addprefix $(BIN_DIR)/$(DIST_DIR)/,$(ENTS))

OBJS := $(ENT_OBJS) $(MOD_OBJS) $(TEST_OBJS)
DEPS := $(ENT_DEPS) $(MOD_DEPS) $(TEST_DEPS)
LIBS := $(MOD_LIBS)
BINS := $(DISTS) $(TEST_BINS)
HEDS := $(API_GENS)

CPPFLAGS += -I$(API_DIR)

all: $(DISTS) $(TEST_BINS)

apis: $(API_GENS)

docs: apis
	doxygen -q

$(OBJS): | apis

$(BIN_DIR)/$(DIST_DIR)/%: $(OUT_DIR)/$(ENT_DIR)/%.o $(MOD_LIBS) \
| $(BIN_DIR)/$(DIST_DIR)
	$(LD_CMD) -o $@ -Wl,--start-group $^ -Wl,--end-group

$(OUT_DIR)/$(ENT_DIR)/%.o: $(ENT_DIR)/%.c | $(OUT_DIR)/$(ENT_DIR)
	$(CC_CMD) -c -o $@ $<

define MODULE_RULES # args: mod

$(OUT_DIR)/$(MOD_DIR)/$(1)/%.o: $(MOD_DIR)/$(1)/$(SRC_DIR)/%.c \
| $(OUT_DIR)/$(MOD_DIR)/$(1)
	$$(CC_CMD) -c -o $$@ $$< \
	-include $(MOD_DIR)/$(1)/$(SRC_DIR)/$(INTERNAL_H)

$(OUT_DIR)/$(MOD_DIR)/$(1)/$(TEST_DIR)/%.o: $(MOD_DIR)/$(1)/$(TEST_DIR)/%.c \
| $(OUT_DIR)/$(MOD_DIR)/$(1)/$(TEST_DIR)
	$$(CC_CMD) -c -o $$@ $$< -include criterion/criterion.h

$(BIN_DIR)/$(TEST_DIR)/$(1): \
$(addprefix $(OUT_DIR)/, \
$(subst .c,.o,$(wildcard $(MOD_DIR)/$(1)/$(TEST_DIR)/*.c))) \
$(OUT_DIR)/$(MOD_DIR)/$(1)/$(LIB_A) \
$(MOD_LIBS) \
| $(BIN_DIR)/$(TEST_DIR)
	$$(LD_CMD) -o $$@ -Wl,--start-group $$^ -Wl,--end-group -lcriterion

$(OUT_DIR)/$(MOD_DIR)/$(1)/$(LIB_A): \
$(addprefix $(OUT_DIR)/,$(subst $(SRC_DIR)/,, \
$(subst .c,.o,$(wildcard $(MOD_DIR)/$(1)/$(SRC_DIR)/*.c)))) \
| $(OUT_DIR)/$(MOD_DIR)/$(mod)
	$$(AR_CMD) $$@ $$^
endef

$(foreach mod,$(MODS),$(eval $(call MODULE_RULES,$(mod))))

$(API_DIR)/%.h: $(MOD_DIR)/%/$(API_SRC) | $(API_DIR)
	cp $< $@

OUT_DIRS := $(patsubst %/,%,$(sort $(dir \
	$(OBJS) $(DEPS) $(LIBS) $(BINS) $(HEDS) \
)))

$(OUT_DIRS):
	mkdir -p $@

clean:
	$(RM) -r $(BIN_DIR) $(OUT_DIR) $(API_DIR) $(DOCS_DIR)

test: $(TEST_BINS)
	$(foreach test,$(TEST_BINS),./$(test);)

-include $(DEPS)
