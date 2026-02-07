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

# Compile C files
%.o: %.c
	@echo "==> CC    $< => $@"
	$(Q)$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

# Generate YACC output
$(YACC_C) $(YACC_H): $(YACC_SRC)
	@echo "==> YACC  $<"
	$(Q)$(YACC) -d $<

# Generate LEX output
$(LEX_C): $(LEX_SRC) $(YACC_H)
	@echo "==> LEX   $<"
	$(Q)$(LEX) -d $<

# Explicitly make lex.yy.o depend on lex.yy.c
lex.yy.o: lex.yy.c y.tab.h

# Explicitly make y.tab.o depend on y.tab.c and lex.yy.c
y.tab.o: y.tab.c lex.yy.c

# Link target
$(TARG): $(OFILES)
	@echo "==> Linking $(TARG)"
	$(Q)$(LD) $(LDFLAGS) $(OFILES) -o $@ $(LIBS)

all: $(TARG)

clean:
	rm -f $(OFILES) $(TARG) $(YACC_C) $(YACC_H) $(LEX_C)

re: clean all

format:
	clang-format -i *.c *.h

PREFIX ?= /usr/local
INSTNAME ?= rmas

install:
	install -m 755 $(TARG) $(PREFIX)/bin/$(INSTNAME)

uninstall:
	rm -f $(PREFIX)/bin/$(INSTNAME)

.PHONY: all clean re install uninstall format
