#include <stdio.h>
#include <string.h>
#include <libgen.h>
#include <stdlib.h>
#include <args.h>
#include <getopt.h>


void print_help(char* name) {

    printf(
        "USAGE: %s [options] file\n"
        "SUMMARY:\n"
        "  -l\n"
        "     Only dump lex, no compile\n"
        "  -v\n"
        "     Enable verbose mode (print more info)",
        basename(name));

    exit(EXIT_FAILURE);
}


struct args parse_args(int argc, char** args) {
    int opt;
    struct args res;

    res.file = NULL;
    res.mode = MODE_DUMPLEX;

    while((opt = getopt(argc, args, "lh")) != -1) {
        switch(opt){
        case 'l':
            break;
        case 'h':
        default:
            print_help(args[0]);
        }
    }
    
    /* Expect the file */
    if(optind<argc-1){
        printf("ERROR: Too many arguments\n");
        print_help(args[0]);
    }else if(optind>=argc){
        printf("ERROR: file param required\n");
        print_help(args[0]);
    }
    res.file = args[optind];

    /* Translate - to /dev/stdin */
    if(strcmp("-", res.file)==0){
        res.file = "/dev/stdin";
    }

    return res;
}
