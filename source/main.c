#include <stdio.h>
#include "server.h"
#include "os_dev.h"
#include "ascii_work.h"


int main( void )
{
    int delta = 0;
    int scanf_ascii_status = 0;

    while ( 1U ) {
        printf("delta = ");
        
        scanf_ascii_status = scanf_ascii(&delta);
        if ( scanf_ascii_status == EOF ) {
            break;
        } else if ( scanf_ascii_status == ERROR_READ_CONSOLE ) {
            printf("Incorrect delta\n");
            continue;
        }

        if ( value_add(delta) == ERROR ) {
            printf("Incorrect delta\n");
            continue;
        }
        printf("{\"value\":%d,\"version\":%d}\n", value_get(), version_get());
    }  
}