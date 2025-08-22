#ifndef LEX_H_
#define LEX_H_

#include <stdint.h>

#include <slice.h>
#include <buffer.h>

/* Different kind of tokens, see the specification to get a prettier list */
enum lex_kind {
    /* Used for troubleshooting */
    TK_ERROR,
    /* To mark end of file */
    TK_EOF,
    /* Spaces */
    TK_SPACES,

    /* Comment */
    TK_COMMENT,

    /* Literals */
    TK_LIT_INT,
    TK_LIT_FLOAT,

    /* A name */
    TK_NAME,

    /* Keywords */
    TK_ABORT,
    TK_ALIGN,
    TK_ALLOC,
    TK_APPEND,
    TK_AS,
    TK_ASSERT,
    TK_BOOL,
    TK_BREAK,
    TK_CASE,
    TK_CONST,
    TK_CONTINUE,
    TK_DEF,
    TK_DEFER,
    TK_DELETE,
    TK_DONE,
    TK_ELSE,
    TK_ENUM,
    TK_EXPORT,
    TK_F32,
    TK_F64,
    TK_FALSE,
    TK_FN,
    TK_FOR,
    TK_FREE,
    TK_I16,
    TK_I32,
    TK_I64,
    TK_I8,
    TK_IF,
    TK_INSERT,
    TK_INT,
    TK_IS,
    TK_LEN,
    TK_LET,
    TK_MATCH,
    TK_NEVER,
    TK_NULL,
    TK_NULLABLE,
    TK_OFFSET,
    TK_OPAQUE,
    TK_RETURN,
    TK_RUNE,
    TK_SIZE,
    TK_STATIC,
    TK_STR,
    TK_STRUCT,
    TK_SWITCH,
    TK_TRUE,
    TK_U8,
    TK_UINT,
    TK_VALIST,
    TK_VASTART,
    TK_VOID,
    TK_YIELD,
    TK__,
    TK_TYPE,
    TK_U16,
    TK_U32,
    TK_U64,
    TK_UINTPTR,
    TK_UNION,
    TK_USE,
    TK_VAARG,
    TK_VAEND,

    /* Attributes */
    TK_AT_FINI,
    TK_AT_INIT,
    TK_AT_OFFSET,
    TK_AT_PACKED,
    TK_AT_SYMBOL,
    TK_AT_TEST,
    TK_AT_THREADLOCAL,
    TK_AT_INVALID,

    /* Operators */
    TK_NOT,     /* !    */
    TK_NOTEQ,   /* !=   */
    TK_MOD,     /* %    */
    TK_MODEQ,   /* %=   */
    TK_AND,     /* &    */
    TK_ANDAND,  /* &&   */
    TK_ANDANDEQ,/* &&=  */
    TK_ANDEQ,   /* &=   */
    TK_LPAR,    /* (    */
    TK_RPAR,    /* )    */
    TK_STAR,    /* *    */
    TK_STAREQ,  /* *=   */
    TK_PLUS,    /* +    */
    TK_PLUSEQ,  /* +=   */
    TK_COMMA,   /* ,    */
    TK_DASH,    /* -    */
    TK_DASHEQ,  /* -=   */
    TK_DOT,     /* .    */
    TK_DOTDOT,  /* ..   */
    TK_DOTDOTDOT,/* ... */
    TK_SLASH,   /* /    */
    TK_SLASHEQ, /* /=   */
    TK_COLON,   /* :    */
    TK_COLONCOLON,  /* :: */
    TK_SEMICOLON, /* ;  */
    TK_LT,      /* <    */
    TK_LTLT,    /* <<   */
    TK_LTLTEQ,  /* <<=  */
    TK_LTEQ,    /* <=   */
    TK_EQ,      /* =    */
    TK_EQEQ,    /* ==   */
    TK_ARROW,   /* =>   */
    TK_GT,      /* >    */
    TK_GTEQ,    /* >=   */
    TK_GTGT,    /* >>   */
    TK_GTGTEQ,  /* >>=  */
    TK_IDK,     /* ?    */
    TK_LSQBRAC, /* [    */
    TK_RSQBRAC, /* ]    */
    TK_SHIFT,   /* ^    */
    TK_SHIFTEQ, /* ^=   */
    TK_SHIFTSHIFT,  /* ^^   */
    TK_SHIFTSHIFTEQ,    /* ^^= */
    TK_LBRAC,   /* {    */
    TK_PIPE,    /* |    */
    TK_PIPEEQ,  /* |=   */
    TK_PIPEPIPE,    /* ||   */
    TK_PIPEPIPEEQ,  /* ||=  */
    TK_RBRAC,   /* }    */
    TK_TILDE,   /* ~    */

    /* Attributes */
    TK_ATTR_FINI,
    TK_ATTR_INIT,
    TK_ATTR_OFFSET,
    TK_ATTR_PACKED,
    TK_ATTR_SYMBOL,
    TK_ATTR_TEST,
    TK_ATTR_THREADLOCAL,
    TK_ATTR_INVALID
};

struct lex_tk {
    enum lex_kind tag;
    uint64_t start, len;
};

/* Lex the given file, the buffer is borrowed, no global state is maintained
 */
struct lex_tk lex(struct buffer*);

/* Convert a token to its string representation
 * The result is stored in an internal buffer and may be overwritten in
 * the next call
*/
const char* lex_strtok(struct lex_tk *tk);

#endif
