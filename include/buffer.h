#ifndef BUFFER_H_
#define BUFFER_H_

#include <stddef.h>
#include <stdint.h>

#define BUFFER_EOF 0xf00

struct buffer {
    uint8_t *buf;
    size_t len, pos;
};

enum buffer_result {
    OK=0,
    NOMEM
};

/* Create a new buffer, the given data is copied.
 */
enum buffer_result buffer_init(struct buffer*, const uint8_t*, size_t);

/* Peek a character (dont consume it) or return
 * BUFFER_EOF if no more characters are left
*/
int16_t buffer_peek(struct buffer*);

/* Consume a character (move the position 1 unit) */
void buffer_consume(struct buffer*);

/* Push data to the buffer, the second parameter is the data, the third
 * is the size
 */
enum buffer_result buffer_feed(struct buffer*, const char*, size_t);

/* Free the resources used by this buffer, after this
 * the buffer and any data associated/borrowed is freed
 */
void buffer_finish(struct buffer*);

#endif
