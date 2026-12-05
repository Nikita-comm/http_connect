#include "server.h"
#include <stdio.h>
#include <string.h>

#define DELTA_MAX ( 100 )
#define DELTA_MIN ( 1 )

static int value = 0;
static int version = 0;

/* Запросы серверу */
#define SERVER_METHOD_GET  ( 1U )
#define SERVER_METHOD_POST ( 2U )

/**
 * @brief Функция суммирования значения счётчика
 *        с показанием пользователя
 * 
 * @param delta_p - показание пользователя для прибавки
 * @return статус выполнения программы:
 *         ERROR_NO - без ошибок
 *         ERROR    - с ошибками
 */
error_t value_add ( const int delta_p )
{
    error_t status_execute = ERROR_NO;

    /* Проверка входных параметров */
    if ( (delta_p < DELTA_MIN) || (delta_p > DELTA_MAX) ) {
        status_execute = ERROR;
    }
    if ( status_execute != ERROR_NO ) {
        return status_execute;
    }

    value += delta_p;
    version++;

    return status_execute;
}

/**
 * @brief Функция возврата значения счётчика
 * 
 * @return значение счётчика
 */
int value_get ( void )
{
    return value;
}


/**
 * @brief Функция возврата значения счётчика
 * 
 * @return значение версии счётчика
 */
int version_get ( void )
{
    return version;
}

enum MHD_Result reply (
    void *cls,
    struct MHD_Connection *connection,
    const char *url,
    const char *method,
    const char *version,
    const char *upload_data,
    size_t *upload_data_size,
    void **req_cls
) {
    enum MHD_Result status_execute = ERROR_NO;

    printf("method = %s, url = %s\n", method, url);
    
    /* Запрос на чтение счётчика */
    if ( (strcmp(method, "GET") == 0) && (strcmp(url, "/counter") == 0) ) {

        /* Формирование ответа */
        char response[48];
        snprintf(response, sizeof(response),
        "{\"value\":%d,\"version\":%d}\n", value_get(), version_get());

        struct MHD_Response *http_response =
        MHD_create_response_from_buffer_copy(strlen(response), response);
        
        /* Формирование заголовка ответа */
        MHD_add_response_header(http_response, "Content-Type", "application/json");

        /* Отправка ответа */
        status_execute = MHD_queue_response(connection, MHD_HTTP_OK, http_response);
    
        /* Удаление ссылки на ответ */
        MHD_destroy_response(http_response);

    /* Запрос на изменение значения счётчика */
    } else if (strcmp(method, "POST") == 0) {

    } else {
        status_execute = MHD_NO;
    }

    return status_execute;
}