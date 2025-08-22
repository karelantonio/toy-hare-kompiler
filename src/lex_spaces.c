#include <stdbool.h>
#include <buffer.h>
#include <lex.h>

bool lex_spaces(struct buffer* b, struct lex_tk* tk) {
    int32_t cnt = 0;

    tk->tag = TK_SPACES;

    while(1){
        switch(buffer_peek(b)){
        case ' ':
        case '\n':
        case '\t':
        case '\r':
            /* XXX: Consider parsing utf-8 characters */
            cnt += 1;
            buffer_consume(b);
            continue;
        default:
            if(cnt>0){
                tk->len = cnt;
                return true;
            }else{
                return false;
            }
        };
    };
}

