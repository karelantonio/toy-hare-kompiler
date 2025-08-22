#include <stdlib.h>
#include <string.h>
#include <buffer.h>


enum buffer_result buffer_init(struct buffer *ret, const uint8_t* val, size_t siz) {
    ret->buf = malloc(siz);
    if(ret->buf == NULL){
        return NOMEM;
    }

    memcpy(ret->buf, val, siz);
    ret->len = siz;
    ret->pos = 0;

    return OK;
}


int16_t buffer_peek(struct buffer* b) {
    if(b->pos >= b->len){
        return BUFFER_EOF;
    }
    return b->buf[b->pos];
}


void buffer_consume(struct buffer* b) {
    b->pos += 1;
}


enum buffer_result buffer_feed(struct buffer* b, const char* s, size_t siz) {
    uint8_t *p;

    if(siz==0){
        /* If siz==0 and s!=NULL, then realloc(...)=NULL */
        /* and later a NULL pointer dereference may occur */
        return OK;
    }
    p = realloc(b->buf, b->len+siz);
    if(p == NULL){
        /* There was no memory left */
        return NOMEM;
    }
    b->buf = p;
    memcpy(b->buf+b->len, s, siz);
    b->len += siz;
    return OK;
}


void buffer_finish(struct buffer* b) {
    free(b->buf);
}
