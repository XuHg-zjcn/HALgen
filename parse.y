/************************************************************************
 * parser MCU register descript file
 * Copyright (C) 2025  Xu Ruijun
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 ************************************************************************/
%{
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "data.h"
int yylex (void);
void yyerror (char const *);
#define NAME_MAXLEN (255)
%}

%define api.value.type union
%token <int> NUM
%token <int> HEXNUM
%token <int> CDOT
%token <void *> KW_PERIPH
%token <void *> KW_BASE
%token <char *> NAME
%nterm <RegItem *> bfdesc
%nterm <RegDesc *> regdesc
%nterm <Register *> reg
%nterm <Periph *>   periph

%%

input:
  %empty
| input line
;

line:
    '\n'
    | reg '\n'       { print_reg_bits_macro("PERIPH", $1); }
    | periph '\n'     { print_periph_macro($1); }

reg:
NAME ':' NUM '=' regdesc                { $$=create_reg($1, $3, $5);}
| NAME ':' NUM '=' '|' CDOT regdesc     { $$=create_reg_left_cdot($1, $3, $7); }
| NAME ':' NUM '=' regdesc CDOT regdesc { $$=create_reg_mid_cdot($1, $3, $5, $7); }
| NAME ':' NUM '=' regdesc CDOT '|'     { $$=create_reg_right_cdot($1, $3, $5); }

bfdesc:
NAME            { $$=regitem($1, 1); }
| NAME ':' NUM  { $$=regitem($1, $3); }

regdesc:
'|' bfdesc '|'         { $$=create_regdesc($2); }
| regdesc bfdesc '|'   { $$=regdesc_pushback($1, $2); }

periph:
KW_PERIPH NAME '(' KW_BASE '=' HEXNUM ')' '\n' { $$=create_periph($2, $6); }
| periph reg '\n'                               { $$=periph_addreg($1, $2); }


%%

int yylex (void)
{
  int c = getchar ();
  /* Skip white space. */
  while (c == ' ' || c == '\t')
    c = getchar ();
 /**/
 /**/
  /* Process numbers. */
  if (isdigit (c))
  {
    if(c == '0'){
      c = getchar();
      if(c == 'x'){
        if(scanf("%x", &yylval.HEXNUM) != 1)
          abort();
        return HEXNUM;
      }else{
        return YYerror;
      }
    }else{
      ungetc (c, stdin);
      if (scanf ("%d", &yylval.NUM) != 1)
        abort ();
      return NUM;
    }
  }
  /* three continue dot */
  if ( c ==  '.' )
  {
    /* Must three continue dot */
    if(getchar() != '.')
      abort();
    if(getchar() != '.')
      abort();
    return CDOT;
  }
  /* Process name string */
  if (isalpha(c)||c=='_'){
    char *str = (char *)malloc(NAME_MAXLEN+1);
    int i=0;
    do{
      str[i++] = c;
      c = getchar();
    }while((isalnum(c)||c=='_') && i<NAME_MAXLEN);
    str[i] = '\0';
    ungetc(c, stdin);
    if(strcmp(str, "Periph") == 0){
      return KW_PERIPH;
    }else if(strcmp(str, "base") == 0){
      return KW_BASE;
    }else{
      yylval.NAME = str;
      return NAME;
    }
  }
  /* Return end-of-input. */
  else if (c == EOF)
    return YYEOF;
  /* Return a single char. */
  else
    return c;
}

 /**/
int
main (void)
{
  return yyparse ();
}
 /**/

#include <stdio.h>

 /**/
/* Called by yyparse on error. */
void
yyerror (char const *s)
{
  fprintf (stderr, "%s\n", s);
}
