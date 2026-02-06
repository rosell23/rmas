include compilation.mk

CFILES=$(wildcard *.c)	# C sources
OFILES=$(patsubst %.c,%.o,$(CFILES)) # objects
YFILES=$(wildcard *.y) # yacc sources
LFILES=$(wildcard *.l) # lex sources

CFILES+=$(patsubst %.y,%.tab.c,$(YFILES) $(LFILES)) # yacc/lex generated c

TARG=rmas

%.o:	%.c
	@echo "==> CC    $< => $@"
	$(Q)$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

%.tab.c:	%.y
	$echo "==> YACC  $< => $@"
	$(Q)$(YACC) $(YFLAGS) $< -o $@

%.tab.c:	%.l
	$echo "==> LEX   $< => $@"
	$(Q)$(LEX) $(LFLAGS) $< -o $@

$(TARG):	$(YFILES) $(LFILES) $(OFILES) # NOTE: order matters
	@# ughh
	@echo "==> Compilation is done, now linking."
	@echo "==> OFILES is '$(OFILES)'"  
	$(Q)$(LD) $(LDFLAGS) $(OFILES) -o $@

all: $(TARG)

clean:
	rm -f $(OFILES) $(TARG) 

re: clean all

format:
	clang-format -i *.c *.h

PREFIX?=/usr/local
INSTNAME?=rmas #  install (binary?) name
install:
	chmod 755 $(TARG)
	cp $(TARG) $(PREFIX)/bin/$(INSTNAME)

uninstall:
	rm -f $(PREFIX)/bin/$(INSTNAME)

.PHONY: all clean re install uninstall format
