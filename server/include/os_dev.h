#ifndef OS_DEV_H
#define OS_DEV_H

#define ERROR_NO           ( 0 )
#define ERROR              ( -1 )
#define ERROR_READ_CONSOLE ( -10 )

#define CYCLE_BREAK(state) \
    if ( state != 0 ) {    \
        break;             \
    }                      \

typedef int error_t;

#endif