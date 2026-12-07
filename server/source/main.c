#include <stdio.h>
#include <microhttpd.h>
#include <string.h>
#include <arpa/inet.h>
#include "server.h"
#include "os_dev.h"
#include "ascii_work.h"

int main( int argc, char **argv )
{
    error_t status_execute = ERROR_NO;

    struct in_addr ip;
    unsigned int port = 0U;

    /* Проверка входных параметров */
    if ( argc != 3 ) {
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
    }
    if ( status_execute != ERROR_NO ) {
        return status_execute;
    }
    
    printf("IP = %s\nPORT = %u\n", argv[1], port);

    /* Полный адрес сервера: IP и PORT */
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_addr = ip,
        .sin_port = htons(port)
    };

    /* Запуск процесса сервера */
    struct MHD_Daemon *daemon = MHD_start_daemon(
        MHD_USE_INTERNAL_POLLING_THREAD |
        MHD_USE_THREAD_PER_CONNECTION,
        0, NULL, NULL,
        reply, NULL,
        MHD_OPTION_SOCK_ADDR_LEN,
        (socklen_t)sizeof(server_addr),
        (const struct sockaddr *)&server_addr,
        MHD_OPTION_NOTIFY_COMPLETED,
        request_completed,
        NULL,
        MHD_OPTION_END
    );

    if ( daemon == NULL ) {
        printf("Server start failed\n");
        status_execute = ERROR;
    } else {
        getchar();
        MHD_stop_daemon(daemon);
    }

    return status_execute;
}