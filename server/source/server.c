#include "server.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <jansson.h>
#include <pthread.h>

#define DELTA_MAX ( 100 )
#define DELTA_MIN ( 1 )

#define BUFFER_REPLY_MAX ( 64 )

typedef struct {
    char data[BUFFER_REPLY_MAX];
    size_t data_size;
    unsigned int status;
} buffer_t;


static int value = 0;
static int version = 0;

static pthread_mutex_t counter_mutex = PTHREAD_MUTEX_INITIALIZER;

/**
 * @brief Функция суммирования значения счётчика
 *        с показанием пользователя
 * 
 * @param delta_p - показание пользователя для прибавки
 * @return статус выполнения программы:
 *         MHD_HTTP_OK          - корректные данные в запросе
 *         MHD_HTTP_BAD_REQUEST - некорректные данные в запросе
 */
static unsigned int value_add ( const int delta_p )
{
    int status_execute = MHD_HTTP_OK;

    /* Проверка входных параметров */
    if ( (delta_p < DELTA_MIN) || (delta_p > DELTA_MAX) ) {
        status_execute = MHD_HTTP_BAD_REQUEST;
    }
    if ( status_execute != MHD_HTTP_OK ) {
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
static int value_get ( void )
{
    return value;
}


/**
 * @brief Функция возврата значения счётчика
 * 
 * @return значение версии счётчика
 */
static int version_get ( void )
{
    return version;
}

/**
 * @brief Функция формирования ответа на запрос по HTTP протоколу
 * 
 * @param connection     - указатель на текущее соединение
 * @param response       - указатель на ответ
 * @param status_execute - индикатор правильности принятых данных
 * @return статус выполнения программы:
 *         MHD_NO  - запрос не обработан
 *         MHD_YES - запрос обработак корректно
 */
static enum MHD_Result response_formation( struct MHD_Connection *connection, const char *response, unsigned int status_execute )
{
    enum MHD_Result status_reply = MHD_NO;

    struct MHD_Response *http_response =
    MHD_create_response_from_buffer_copy(strlen(response), response);
        
    /* Формирование заголовка ответа */
    MHD_add_response_header(http_response, "Content-Type", "application/json");

    /* Отправка ответа */
    status_reply = MHD_queue_response(connection, status_execute, http_response);
    
    /* Удаление ссылки на ответ */
    MHD_destroy_response(http_response);

    return status_reply;
}

/**
 * @brief Функция для получения данных JSON структуры по названию поля
 * 
 * @param data_json - указатель на структуру JSON
 * @param field     - указатель на название числового поля JSON
 * @param value     - указатель на переменную, куда положить результат
 * @return статус выполнения программы
 */
static unsigned int json_parsing ( const json_t *data_json, const char *field, int *value )
{
    unsigned int status_execute = MHD_HTTP_OK;
    json_int_t value_temp = 0;

    if ( data_json != NULL ) {
        json_t *object_json = json_object_get(data_json, field);
        if ( json_is_integer(object_json) ) {
            value_temp = json_integer_value(object_json);
            /* Проверка выхода числа за границу 32 бит */
            if ( value_temp & ~((json_int_t) 0x7FFFFFFF) ) {
                status_execute = MHD_HTTP_BAD_REQUEST;
            } else {
                *value = (int) value_temp;
            }
        } else {
            status_execute = MHD_HTTP_BAD_REQUEST;
        }
    } else {
        status_execute = MHD_HTTP_BAD_REQUEST;
    }

    return status_execute;
}

/**
 * @brief Функция обработк заверешния соединения с клиентом
 * 
 * @param cls        - указатель на данные, переданные программой
 * @param connection - указатель на текущее соединение
 * @param req_cls    - указатель на освобождаемый участок памяти
 * @return статус выполнения программы
 */
void request_completed (
    void *cls,
    struct MHD_Connection *connection,
    void **req_cls,
    enum MHD_RequestTerminationCode toe
) {
    /* Очистка памяти */
    free(*req_cls);
    *req_cls = NULL;
}

/**
 * @brief Функция обработка запроса по HTTP протоколу
 * 
 * @param cls              - указатель на данные, переданные программой
 * @param connection       - указатель на текущее соединение
 * @param url              - указатель на исполняемую функцию
 * @param method           - указатель на тип запроса
 * @param version          - указатель на версию протокола
 * @param upload_data      - указатель на принятые данные
 * @param upload_data_size - указатель на размер принятых данных
 * @param req_cls          - указатель на данные для одного запроса
 * @return статус выполнения программы:
 *         MHD_NO  - запрос не обработан
 *         MHD_YES - запрос обработак корректно
 */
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
    enum MHD_Result status_reply = MHD_YES;
    buffer_t *buffer_reply = *req_cls;

    printf("method = %s, url = %s\n", method, url);
    
    do {

        /* Запрос на чтение счётчика */
        if ( (strcmp(method, "GET") == 0) && (strcmp(url, "/counter") == 0) ) {

            /* Формирование ответа */
            char response[48];
            pthread_mutex_lock(&counter_mutex);
            snprintf(response, sizeof(response),
            "{\"value\":%d,\"version\":%d}\n", value_get(), version_get());
            pthread_mutex_unlock(&counter_mutex);
            status_reply = response_formation(connection, response, MHD_HTTP_OK);

        /* Запрос на изменение значения счётчика */
        } else if ( (strcmp(method, "POST") == 0) && (strcmp(url, "/counter/increments") == 0) ) {

            /* Пришел заголовок */
            if ( (*upload_data_size == 0) && (*req_cls == NULL) ) {

                /* Выделение памяти для одного клиента */
                buffer_reply = calloc(1, sizeof(buffer_t));
                if ( buffer_reply == NULL ) {
                    status_reply = MHD_NO;
                    break;
                }
                *req_cls = buffer_reply;
                buffer_reply->status = MHD_HTTP_OK;
                status_reply = MHD_YES;
            
            /* Пришли данные */
            } else if ( (*upload_data_size != 0) && (*req_cls != NULL) ) {

                if ( (buffer_reply->data_size + *upload_data_size) <= BUFFER_REPLY_MAX ) {

                    /* Считывание данных */
                    for ( size_t i = 0; i < *upload_data_size; i++ ) {
                        buffer_reply->data[i + buffer_reply->data_size] = *(upload_data + i);
                    }

                    /* Расчёт количества принятых данных */
                    buffer_reply->data_size += *upload_data_size;

                } else {
                    buffer_reply->status = MHD_HTTP_CONTENT_TOO_LARGE;
                }

                *upload_data_size = 0;
                status_reply = MHD_YES;

            /* Приняты все данные */
            } else if ( (*upload_data_size == 0) && (*req_cls != NULL) ) {

                /* Получение необходимых данных из JSON формата */
                int value = 0;
                json_t *data_json = json_loadb(buffer_reply->data, buffer_reply->data_size, 0, NULL);
                if ( buffer_reply->status == MHD_HTTP_OK ) {
                    buffer_reply->status = json_parsing(data_json, "delta", &value);
                }
                json_decref(data_json);

                /* Обработка данных */
                pthread_mutex_lock(&counter_mutex);
                if ( buffer_reply->status == MHD_HTTP_OK ) {
                    buffer_reply->status = value_add(value);
                }

                /* Формирование ответа */
                char response[48];
                snprintf(response, sizeof(response),
                "{\"value\":%d,\"version\":%d}\n", value_get(), version_get());
                pthread_mutex_unlock(&counter_mutex);
                status_reply = response_formation(connection, response, buffer_reply->status);

            /* Некорректный запрос */
            } else {
                status_reply = MHD_NO;
            }

        } else {
            status_reply = MHD_NO;
        }

    } while ( 0 );

    return status_reply;
}