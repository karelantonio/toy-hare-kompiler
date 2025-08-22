#include <stdbool.h>
#include <lex.h>

/* |
 * v these methods are not listed in `lex.h`
*/

/* Reduce a comment */
bool lex_comment(struct buffer* b, struct lex_tk* tk);

/* Reduce the keywords or names */
bool lex_kw_or_name(struct buffer* b, struct lex_tk* tk);


/* Reduce the operators */
bool lex_opers(struct buffer* b, struct lex_tk* tk);


/* Reduce the spaces in the buffer */
bool lex_spaces(struct buffer* b, struct lex_tk* tk);

/* Reduce attributes in the buffer */
bool lex_attrs(struct buffer* b, struct lex_tk* tk);


struct lex_tk lex(struct buffer* b) {
    struct lex_tk tk;
    size_t pos = b->pos;

    tk.start = b->pos;
    tk.len = 0;

    /* Check for EOF */
    if(b->pos >= b->len){
        tk.tag = TK_EOF;
        return tk;
    }

    if(lex_spaces(b, &tk)){
        return tk;
    };

    b->pos = pos; /* reset state */
    if(lex_comment(b, &tk)){
        return tk;
    }

    b->pos = pos;
    if(lex_attrs(b, &tk)){
        return tk;
    }

    b->pos = pos;
    if(lex_kw_or_name(b, &tk)){
        return tk;
    }

    b->pos = pos;
    if(lex_opers(b, &tk)){
        return tk;
    }

    b->pos = pos;
    tk.len = 0;
    tk.tag = TK_ERROR;
    return tk;
}


