include compilation.mk

TARG := rmas

YACC_SRC := rmas-gram.y
LEX_SRC  := rmas-lex.l

YACC_C   := y.tab.c
YACC_H   := y.tab.h
LEX_C    := lex.yy.c

CFILES := $(filter-out $(YACC_C) $(LEX_C),$(wildcard *.c)) \
          $(YACC_C) $(LEX_C)

OFILES := $(CFILES:.c=.o)

DEPFILES := $(CFILES:.c=.d)
-include $(DEPFILES)

# Compile C files with dependency generation
%.o: %.c
	@echo "==> CC    $< => $@"
	$(Q)$(CC) $(CFLAGS) $(CPPFLAGS) -MMD -MP -MF $(@:.o=.d) -c $< -o $@

# Special dependencies for files that need generated headers
rmas.o: rmas.c $(YACC_H)

$(YACC_C) $(YACC_H): $(YACC_SRC)
	@echo "==> YACC  $<"
	$(Q)$(YACC) $(YFLAGS) $<

$(LEX_C): $(LEX_SRC) $(YACC_H)
	@echo "==> LEX   $<"
	$(Q)$(LEX) $(LFLAGS) $<

$(TARG): $(OFILES)
	@echo "==> Linking $(TARG)"
	$(Q)$(LD) $(LDFLAGS) $(OFILES) -o $@ $(LIBS)

all: $(TARG)

clean:
	rm -f $(OFILES) $(TARG) $(YACC_C) $(YACC_H) $(LEX_C) $(DEPFILES)

re: clean all

format:
	clang-format -i *.c *.h

test: $(TARG)
	@echo "==> Running basic test..."
	./$(TARG) --help || true

PREFIX ?= /usr/local
INSTNAME ?= rmas

install: $(TARG)
	install -m 755 $(TARG) $(PREFIX)/bin/$(INSTNAME)

uninstall:
	rm -f $(PREFIX)/bin/$(INSTNAME)

.PHONY: all clean re install uninstall format test
