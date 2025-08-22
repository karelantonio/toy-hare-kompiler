#!/bin/bash
# The data is read from stdin
grep 'TK_' - | awk '{print $1}' | sed 's/,.*$//' | awk '
BEGIN {
    printf "#include <lex.h>\n"
    printf "\n"
    printf "const char* lex_strtok(struct lex_tk* tk) {\n"
    printf "    switch(tk->tag){\n"
}

{
    printf "    case %s: return \"%s\";\n", $1, $1
}

END {
    printf "    default: return \"Unknown token\";\n"
    printf "    }\n"
    printf "}\n"
}'
