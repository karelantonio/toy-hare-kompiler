#include <stdbool.h>
#include <buffer.h>
#include <lex.h>

#define TAG_CHOOSE(b,tk,what,ontrue,onfalse) \
    if(buffer_peek(b)==what) {\
        buffer_consume(b);\
        tk->tag=ontrue;\
    }else{\
        tk->tag=onfalse;\
    }


bool lex_opers(struct buffer* b, struct lex_tk* tk) {
    int32_t start = b->pos;

    switch(buffer_peek(b)) {
    case '!':
        buffer_consume(b);
        /* != */
        
        TAG_CHOOSE(b,tk,'=',TK_NOTEQ,TK_NOT);
        goto done;

    case '%':
        buffer_consume(b);
        /* %= */

        TAG_CHOOSE(b,tk,'=',TK_MODEQ, TK_MOD)
        goto done;

    case '&':
        buffer_consume(b);
        /* && &&= &= */
        
        switch(buffer_peek(b)){
        case '&':
            buffer_consume(b);

            TAG_CHOOSE(b,tk,'=',TK_ANDANDEQ,TK_ANDAND);
            break;
        case '=':
            buffer_consume(b);
            tk->tag = TK_ANDEQ;
            break;
        default:
            tk->tag = TK_AND;
        }
        goto done;

    case '(':
        buffer_consume(b);
        tk->tag = TK_LPAR;
        goto done;

    case ')':
        buffer_consume(b);
        tk->tag = TK_RPAR;
        goto done;

    case '*':
        buffer_consume(b);
        /* *= */
        
        TAG_CHOOSE(b,tk,'=',TK_STAREQ,TK_STAR);
        goto done;

    case '+':
        buffer_consume(b);
        /* += */
    
        TAG_CHOOSE(b,tk,'=',TK_PLUSEQ,TK_PLUS);
        goto done;

    case ',':
        buffer_consume(b);
        
        tk->tag = TK_COMMA;
        goto done;

    case '-':
        buffer_consume(b);
        /* -= */

        TAG_CHOOSE(b,tk,'=',TK_DASHEQ,TK_DASH);
        goto done;

    case '.':
        buffer_consume(b);
        /* .. ... */

        if(buffer_peek(b)=='.'){
            buffer_consume(b);

            if(buffer_peek(b)=='.'){
                buffer_consume(b);
                tk->tag = TK_DOTDOTDOT;
            }else{
                tk->tag = TK_DOTDOT;
            }

        }else{
            tk->tag = TK_DOT;
        }
        goto done;

    case '/':
        buffer_consume(b);
        /* /= */

        TAG_CHOOSE(b,tk,'=',TK_SLASHEQ,TK_SLASH);
        goto done;

    case ':':
        buffer_consume(b);
        /* :: */

        TAG_CHOOSE(b,tk,':',TK_COLONCOLON,TK_COLON);
        goto done;

    case ';':
        buffer_consume(b);

        tk->tag = TK_SEMICOLON;
        goto done;

    case '<':
        buffer_consume(b);
        /* << <<= <= */

        switch(buffer_peek(b)){
        case '<':
            buffer_consume(b);
            TAG_CHOOSE(b,tk,'=',TK_LTLTEQ,TK_LTLT);
            break;
        case '=':
            buffer_consume(b);
            tk->tag = TK_LTEQ;
            break;
        default:
            tk->tag = TK_LT;
        }
        goto done;

    case '=':
        buffer_consume(b);
        /* == => */
        
        switch(buffer_peek(b)){
        case '=':
            buffer_consume(b);
            tk->tag = TK_EQEQ;
            break;
        case '>':
            buffer_consume(b);
            tk->tag = TK_ARROW;
            break;
        default:
            tk->tag = TK_EQ;
        }
        goto done;

    case '>':
        buffer_consume(b);
        /* >= >> >>= */
        
        switch(buffer_peek(b)){
        case '>':
            buffer_consume(b);

            TAG_CHOOSE(b,tk,'=',TK_GTGTEQ,TK_GTGT);

            break;
        case '=':
            buffer_consume(b);
            tk->tag = TK_GTEQ;
            break;
        default:
            tk->tag = TK_GT;
        }
        goto done;

    case '?':
        buffer_consume(b);

        tk->tag = TK_IDK;
        goto done;

    case '[':
        buffer_consume(b);

        tk->tag = TK_LSQBRAC;
        goto done;

    case ']':
        buffer_consume(b);

        tk->tag = TK_RSQBRAC;
        goto done;

    case '^':
        buffer_consume(b);
        /* ^= ^^ ^^= */

        switch(buffer_peek(b)){
        case '^':
            buffer_consume(b);
            TAG_CHOOSE(b,tk,'=',TK_SHIFTSHIFTEQ,TK_SHIFTSHIFT);
            break;
        case '=':
            buffer_consume(b);
            tk->tag = TK_SHIFTEQ;
            break;
        default:
            tk->tag = TK_SHIFT;
        }
        goto done;

    case '{':
        buffer_consume(b);
        
        tk->tag = TK_LBRAC;
        goto done;

    case '|':
        buffer_consume(b);
        /* |= || ||= */

        switch(buffer_peek(b)){
        case '|':
            buffer_consume(b);

            TAG_CHOOSE(b,tk,'=',TK_PIPEPIPEEQ,TK_PIPEPIPE);
            break;
        case '=':
            buffer_consume(b);
            tk->tag = TK_PIPEEQ;
            break;
        default:
            tk->tag = TK_PIPE;
        }
        goto done;

    case '}':
        buffer_consume(b);
        
        tk->tag = TK_RBRAC;
        goto done;

    case '~':
        buffer_consume(b);
        
        tk->tag = TK_TILDE;
        goto done;

    default:
        goto invalid;
    }

invalid:
    tk->tag = TK_ERROR;
    return false;
done:
    tk->len = b->pos - start;
    return true;
}

/*

! !=
% %=
& && &&= &=
(
)
* *=
+ +=
,
- -=
. .. ...
/ /=
: ::
;
< << <<= <=
= == =>
> >= >> >>=
?
[
]
^ ^= ^^ ^^=
{
| |= || ||=
}
~

*/
