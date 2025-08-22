#ifndef ARGS_H_
#define ARGS_H_


enum mode {
    MODE_DUMPLEX
};


struct args {
    const char* file;
    enum mode mode;
};

/* Parse the given arguments, or exit on error */
struct args parse_args(int,char**args);

#endif
