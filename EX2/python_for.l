%{
#include <stdio.h>
%}

%%
"for"|"in"|"range"|"print"|"pass"   { printf("%-15s : Keyword\n", yytext); }
[a-zA-Z_][a-zA-Z0-9_]*              { printf("%-15s : Identifier\n", yytext); }
[0-9]+                              { printf("%-15s : Constant/Literal\n", yytext); }
"+"|"-"|"*"|"/"|"="|"=="            { printf("%-15s : Operator\n", yytext); }
":"|"("|")"|","                     { printf("%-15s : Delimiter\n", yytext); }
[ \t]+                              { /* Ignore spaces and tabs for basic tokenization */ }
"\n"                                { /* Ignore newlines */ }
.                                   { printf("%-15s : Unrecognized Character\n", yytext); }
%%

int yywrap() {
    return 1;
}

int main() {
    printf("Enter Python for loop code (Press Ctrl+D to end input):\n");
    printf("----------------------------------------------------------\n");
    yylex();
    return 0;
}
