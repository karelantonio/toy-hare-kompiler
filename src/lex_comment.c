#include <stdbool.h>
#include <buffer.h>
#include <lex.h>

bool lex_comment(struct buffer* b, struct lex_tk* tk) {
    tk->tag = TK_COMMENT;

    /* First slash */
    if(buffer_peek(b)!='/'){
        tk->tag = TK_ERROR;
        tk->len = 0;
        return false;
    }
    buffer_consume(b);
    
    /* Second slash */
    if(buffer_peek(b)!='/'){
        tk->tag = TK_ERROR;
        tk->len = 0;
        return false;
    }
    buffer_consume(b);

    /* Any other than \n */
    while(1){
        if(buffer_peek(b)=='\n'){
            buffer_consume(b);
            break;
        }
        buffer_consume(b);
    }

    return true;
}
