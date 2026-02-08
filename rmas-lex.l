%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "y.tab.h"

extern YYSTYPE yylval;

/* have we seen a % ? */
static int saw_percent = 0;

/* convenience */
#ifndef strdup
char *strdup(const char *s) {
	size_t n = strlen(s) + 1;
	char *p = malloc(n);
	if (p) memcpy(p, s, n);
	return p;
}
#endif
%}

%option yylineno

ID	[A-Za-z_\.][A-Za-z0-9_\.!]*
HEXNUM	(0[xX][0-9A-Fa-f]+)|([0-9A-Fa-f]+'h')
DECNUM	[0-9]+
OCTNUM	0[0-8]+
NUM	({HEXNUM}|{DECNUM}|{OCTNUM})
WS	[ \t\r]+

%%

{WS}				{ /* skip whitespace */ }
"#".*				{ /* comment to end of line */ }
";".*				{ /* comment to end of line */ }
"//".*				{ /* C++ style comment */ }

\n				{ ++yylineno; return '\n'; }

":"				{ return COLON; }
","				{ return COMMA; }
"%"				{ saw_percent = 1; return PERCENT; }

([A-Za-z_][A-Za-z0-9_]*|[-]?[0-9]+)?\([^\)\n]*\)	{
	/* return as pointer-like token: store string in pval */
	yylval.pval = strdup(yytext);
	return PVAL;
}

{NUM}				{
	long val = 0;
	if (yytext[0]=='0' && (yytext[1]=='x' || yytext[1]=='X'))
		val = strtol(yytext, NULL, 16);
	else if (yytext[0]=='0')
		val = strtol(yytext, NULL, 8);
	else
		val = strtol(yytext, NULL, 10);
	yylval.ival = (int)val;
	return IVAL;
}

{ID}":"				{
	yyless(yyleng - 1);
	yylval.sval = strdup(yytext);
	return LABEL;
}

{ID}				{
	if (saw_percent) {
		saw_percent = 0;
		yylval.sval = strdup(yytext);
		return REGISTER;
	} else {
		yylval.sval = strdup(yytext);
		return OP;
	}
}

%%

int yywrap(void) { return 1; }

