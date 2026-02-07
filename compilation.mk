CC=tcc
YACC=yacc
LEX=lex
LD=$(CC)

CFLAGS=-Wall -g -std=c99 -pedantic -Wall -Werror -Wno-unused -Wno-unused-function -Wno-unused-parameter
YFLAGS=-d
LFLAGS=	# NOTE: not to be confused with LDFLAGS
CPPFLAGS=-DVERSION='"v0.1dev"' -DVERSION_DATE='"6.2.2026"'
LDFLAGS=# -static | shocking news: glibc doesn't like static linking :(

#: You know the trick
V?=0
ifeq ($(V),0)
	Q=@
	export Q
else
	Q=
	export Q #	<-- unnecessary
endif

#: Same as above, but for debugging
D?=1
ifeq ($(D),1)
	CFLAGS+=-DDEBUG -g -O0
else
	CFLAGS+=-O2 -DNDEBUG
endif
