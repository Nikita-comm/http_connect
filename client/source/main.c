#include <stdio.h>
#include <stdint.h>
#include <pthread.h>
#include <string.h>
#include <arpa/inet.h>
#include <curl/curl.h>
#include "client.h"
#include "os_dev.h"
#include "ascii_work.h"

void worker_thread( void )
{

}

int main( int argc, char **argv )
{
    error_t status_execute = ERROR_NO;

    struct in_addr ip;
    uint32_t port = 0U;
    uint32_t numb_operation = 0U;
    uint32_t delta = 0U;

    /* Проверка входных параметров */
    if ( argc != 5 ) {
        printf("Incorrect number arguments, wait: IP PORT\n");
        status_execute = ERROR;
    } else if ( inet_pton(AF_INET, argv[1], &ip) != 1 ) {
        printf("Incorrect ip address\n");
        status_execute = ERROR;
    } else if ( (status_execute=dec_from_string( argv[2], &port )) != ERROR_NO ) {
        printf("Incorrect port number\n");
    } else if ( (port < 1U) || (port > 65535U) ) {
        printf("Incorrect port number\n");
        status_execute = ERROR;
    } else if ( (status_execute=dec_from_string( argv[3], &numb_operation )) != ERROR_NO ) {
        printf("Incorrect operation number\n");
        status_execute = ERROR;
    } else if ( (status_execute=dec_from_string( argv[4], &delta )) != ERROR_NO ) {
        printf("Incorrect delta\n");
        status_execute = ERROR;
    } else if ( (delta < 1U) || (delta > 100U) ) {
        printf("Incorrect delta\n");
        status_execute = ERROR;
    }
    if ( status_execute != ERROR_NO ) {
        return status_execute;
    }
    
    printf("IP = %s\nPORT = %u\nNUMBER OPERATION = %u\nDELTA = %u\n", argv[1], port, numb_operation, delta);

    
    status_execute = ping_request(argv[1]);
    if ( status_execute != ERROR_NO ) {
        printf("Ping failed\n");
    }

    do {
        CURLcode status_curl = curl_global_init(CURL_GLOBAL_DEFAULT);
        CYCLE_BREAK(status_curl);

        /* Отправить запросы серверу */
        if ( status_curl == CURLE_OK ) {
            status_curl = request_formation(argv[1], port, "GET", 0);
            CYCLE_BREAK(status_curl);

            for ( size_t i = 0; i < numb_operation; i++ ) {
                status_curl = request_formation(argv[1], port, "POST", delta);
                CYCLE_BREAK(status_curl);
            }
            CYCLE_BREAK(status_curl);

            status_curl = request_formation(argv[1], port, "GET", 0);
            CYCLE_BREAK(status_curl);
        }
    } while ( 0 );

    curl_global_cleanup();

    return status_execute;
}