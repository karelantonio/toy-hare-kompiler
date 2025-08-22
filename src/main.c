#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <args.h>
#include <buffer.h>
#include <lex.h>


/* Read the entire file into that buffer, on error close
 * the file and exit
 */
void read_to_buffer(FILE* f, struct buffer* b) {
#define BUFSZ 10240
    char data[BUFSZ];
    size_t cnt;

    while(!feof(f)){
        
        cnt = fread(data, sizeof(*data), BUFSZ, f);
        if(cnt<=0){
            fclose(f); /* Ignore error here */
            perror("Error reading file");
            exit(EXIT_FAILURE);
        }
        buffer_feed(b, data, cnt);
    }
}


int main(int argc, char **args) {
    struct args cmd = parse_args(argc, args);
    struct lex_tk* tokens = NULL;
    size_t lex_cnt,i;
    FILE *f;

    /* Create the buffer */
    struct buffer buf;
    buffer_init(&buf, NULL, 0);

    /* Open the file */
    if((f = fopen(cmd.file, "rw")) == NULL){
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    /* Read the file */
    read_to_buffer(f, &buf);

    /* Close the file */
    if(fclose(f) != 0){
        perror("Error closing file");
        exit(EXIT_FAILURE);
    }

    /* Lex the contents */
    lex_cnt = 0;

    while(1){
        tokens = realloc(tokens, sizeof(struct lex_tk)*(lex_cnt+1));
        if(tokens==NULL){
            perror("Could not allocate more memory");
            exit(EXIT_FAILURE);
        }
        tokens[lex_cnt] = lex(&buf);

        if(tokens[lex_cnt].tag == TK_ERROR){
            printf("Lex error at character: %ld\n", tokens[lex_cnt].start);
            printf("Near: %.5s...\n", buf.buf + tokens[lex_cnt].start);
            printf("Hex code: 0x%02X\n", buf.buf[tokens[lex_cnt].start]);
            exit(EXIT_FAILURE);
        }else if(tokens[lex_cnt].tag == TK_EOF){
            break;
        }

        lex_cnt += 1;
    }

    /* If the mode is dump lex, do that and exit */
    if(cmd.mode == MODE_DUMPLEX){
        
        printf("Total: %ld tokens\n", lex_cnt);

        for(i=0; i<lex_cnt; i++){
            puts(lex_strtok(tokens+i));
        }

        return EXIT_SUCCESS;
    }

    return EXIT_SUCCESS;
}
