#include <stdbool.h>
#include <buffer.h>
#include <lex.h>

#define CHECK_TERMINAL(b,tk) \
    c=buffer_peek(b);\
    if( ('a'<=c&&c<='z')||('A'<=c&&c<='Z')||c=='_'||('0'<=c&&c<='9') )\
        goto invalid_attr;\
    else {};


bool lex_attrs(struct buffer* b, struct lex_tk* tk) {
    int16_t c;
    int32_t start = b->pos;

    /* st_0: (empty string) */
    c = buffer_peek(b);
    switch(c){
    case '@': buffer_consume(b); goto st_1;
    default:
        goto literally_invalid;
    }

st_1: /* @ */
    c = buffer_peek(b);
    switch(c){
    case 'f': buffer_consume(b); goto st_2;
    case 'i': buffer_consume(b); goto st_6;
    case 'o': buffer_consume(b); goto st_10;
    case 'p': buffer_consume(b); goto st_16;
    case 's': buffer_consume(b); goto st_22;
    case 't': buffer_consume(b); goto st_28;
    default:
        if( ('a'<=c&&c<='z') || ('A'<=c&&c<='Z') || (c=='_') ){
            goto invalid_attr;
        }else{
            goto literally_invalid;
        }
    }

st_2: /* @f */
    c = buffer_peek(b);
    switch(c){
    case 'i': buffer_consume(b); goto st_3;
    default:
        goto invalid_attr;
    }

st_3: /* @fi */
    c = buffer_peek(b);
    switch(c){
    case 'n': buffer_consume(b); goto st_4;
    default:
        goto invalid_attr;
    }

st_4: /* @fin */
    c = buffer_peek(b);
    switch(c){
    case 'i': buffer_consume(b); goto st_5;
    default:
        goto invalid_attr;
    }

st_5: /* @fini */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_ATTR_FINI;
    goto done;

st_6: /* @i */
    c = buffer_peek(b);
    switch(c){
    case 'n': buffer_consume(b); goto st_7;
    default:
        goto invalid_attr;
    }

st_7: /* @in */
    c = buffer_peek(b);
    switch(c){
    case 'i': buffer_consume(b); goto st_8;
    default:
        goto invalid_attr;
    }

st_8: /* @ini */
    c = buffer_peek(b);
    switch(c){
    case 't': buffer_consume(b); goto st_9;
    default:
        goto invalid_attr;
    }

st_9: /* @init */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_ATTR_INIT;
    goto done;

st_10: /* @o */
    c = buffer_peek(b);
    switch(c){
    case 'f': buffer_consume(b); goto st_11;
    default:
        goto invalid_attr;
    }

st_11: /* @of */
    c = buffer_peek(b);
    switch(c){
    case 'f': buffer_consume(b); goto st_12;
    default:
        goto invalid_attr;
    }

st_12: /* @off */
    c = buffer_peek(b);
    switch(c){
    case 's': buffer_consume(b); goto st_13;
    default:
        goto invalid_attr;
    }

st_13: /* @offs */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_14;
    default:
        goto invalid_attr;
    }

st_14: /* @offse */
    c = buffer_peek(b);
    switch(c){
    case 't': buffer_consume(b); goto st_15;
    default:
        goto invalid_attr;
    }

st_15: /* @offset */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_ATTR_OFFSET;
    goto done;

st_16: /* @p */
    c = buffer_peek(b);
    switch(c){
    case 'a': buffer_consume(b); goto st_17;
    default:
        goto invalid_attr;
    }

st_17: /* @pa */
    c = buffer_peek(b);
    switch(c){
    case 'c': buffer_consume(b); goto st_18;
    default:
        goto invalid_attr;
    }

st_18: /* @pac */
    c = buffer_peek(b);
    switch(c){
    case 'k': buffer_consume(b); goto st_19;
    default:
        goto invalid_attr;
    }

st_19: /* @pack */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_20;
    default:
        goto invalid_attr;
    }

st_20: /* @packe */
    c = buffer_peek(b);
    switch(c){
    case 'd': buffer_consume(b); goto st_21;
    default:
        goto invalid_attr;
    }

st_21: /* @packed */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_ATTR_PACKED;
    goto done;

st_22: /* @s */
    c = buffer_peek(b);
    switch(c){
    case 'y': buffer_consume(b); goto st_23;
    default:
        goto invalid_attr;
    }

st_23: /* @sy */
    c = buffer_peek(b);
    switch(c){
    case 'm': buffer_consume(b); goto st_24;
    default:
        goto invalid_attr;
    }

st_24: /* @sym */
    c = buffer_peek(b);
    switch(c){
    case 'b': buffer_consume(b); goto st_25;
    default:
        goto invalid_attr;
    }

st_25: /* @symb */
    c = buffer_peek(b);
    switch(c){
    case 'o': buffer_consume(b); goto st_26;
    default:
        goto invalid_attr;
    }

st_26: /* @symbo */
    c = buffer_peek(b);
    switch(c){
    case 'l': buffer_consume(b); goto st_27;
    default:
        goto invalid_attr;
    }

st_27: /* @symbol */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_ATTR_SYMBOL;
    goto done;

st_28: /* @t */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_29;
    case 'h': buffer_consume(b); goto st_32;
    default:
        goto invalid_attr;
    }

st_29: /* @te */
    c = buffer_peek(b);
    switch(c){
    case 's': buffer_consume(b); goto st_30;
    default:
        goto invalid_attr;
    }

st_30: /* @tes */
    c = buffer_peek(b);
    switch(c){
    case 't': buffer_consume(b); goto st_31;
    default:
        goto invalid_attr;
    }

st_31: /* @test */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_ATTR_TEST;
    goto done;

st_32: /* @th */
    c = buffer_peek(b);
    switch(c){
    case 'r': buffer_consume(b); goto st_33;
    default:
        goto invalid_attr;
    }

st_33: /* @thr */
    c = buffer_peek(b);
    switch(c){
    case 'e': buffer_consume(b); goto st_34;
    default:
        goto invalid_attr;
    }

st_34: /* @thre */
    c = buffer_peek(b);
    switch(c){
    case 'a': buffer_consume(b); goto st_35;
    default:
        goto invalid_attr;
    }

st_35: /* @threa */
    c = buffer_peek(b);
    switch(c){
    case 'd': buffer_consume(b); goto st_36;
    default:
        goto invalid_attr;
    }

st_36: /* @thread */
    c = buffer_peek(b);
    switch(c){
    case 'l': buffer_consume(b); goto st_37;
    default:
        goto invalid_attr;
    }

st_37: /* @threadl */
    c = buffer_peek(b);
    switch(c){
    case 'o': buffer_consume(b); goto st_38;
    default:
        goto invalid_attr;
    }

st_38: /* @threadlo */
    c = buffer_peek(b);
    switch(c){
    case 'c': buffer_consume(b); goto st_39;
    default:
        goto invalid_attr;
    }

st_39: /* @threadloc */
    c = buffer_peek(b);
    switch(c){
    case 'a': buffer_consume(b); goto st_40;
    default:
        goto invalid_attr;
    }

st_40: /* @threadloca */
    c = buffer_peek(b);
    switch(c){
    case 'l': buffer_consume(b); goto st_41;
    default:
        goto invalid_attr;
    }

st_41: /* @threadlocal */
    CHECK_TERMINAL(b,tk);
    tk->tag = TK_ATTR_THREADLOCAL;
    goto done;

invalid_attr:
    tk->tag = TK_ATTR_INVALID;
    
    while(1){
        c = buffer_peek(b);
        if( ('a'<=c && c<='z') || ('A'<=c && c<='Z') || c=='_' || ('0'<=c&&c<='9') ){
            buffer_consume(b);
        }else{
            goto done;
        }
    }
    goto done;
literally_invalid:
    tk->tag = TK_ERROR;
    return false;
done:
    tk->len = b->len - start;
    return true;
}
