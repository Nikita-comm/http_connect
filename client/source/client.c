#include "client.h"
#include <stdio.h>
#include <spawn.h>
#include <sys/wait.h>
#include <arpa/inet.h>
#include <string.h>
#include <jansson.h>

#define BUFFER_REPLY_MAX ( 64 )

typedef struct {
    char data[BUFFER_REPLY_MAX];
    size_t data_size;
} buffer_t;

/**
 * @brief Функция отправки ping запроса
 * 
 * @param ip - IP сервера
 * @return статус выполнения программы
 */
error_t ping_request( const char* ip )
{
    error_t status_execute = ERROR_NO;
    char ip_copy[INET_ADDRSTRLEN];

    /* Проверка начальных условий */
    if ( strlen(ip) >= sizeof(ip_copy) ) {
        status_execute = ERROR;
    }
    if ( status_execute != ERROR_NO ) {
        return status_execute;
    }

    strcpy(ip_copy, ip);

    pid_t pid_ping;
    const char file[] = "ping";
    extern char **environ;
    char *const ping_args[] = {
        "ping",  /* Запускаемая программа        */
        "-4",    /* IPv4                         */
        "-c",    /* Количество запросов:         */
        "1",     /* 1                            */
        "-w",    /* Максимальное работы ping:    */
        "2",     /* 2 сек                        */
        ip_copy, /* IP                           */
        NULL
    };

    /* Сформировать ping-запрос */
    status_execute = posix_spawnp( &pid_ping, file, NULL, NULL, ping_args, environ );
    printf("Echo Request process start\n");

    /* Дождаться ответа ping-запроса */
    if ( status_execute == ERROR_NO ) {

        if ( waitpid(pid_ping, &status_execute, 0) == pid_ping ) {
            if ( WIFEXITED(status_execute) ) {
                switch ( WEXITSTATUS(status_execute) ) {
                    case 0:
                        printf("Echo Reply reseive\n");
                        break;

                    case 1:
                        printf("ICMP timeout\n");
                        break;

                    case 2:
                        printf("Error ping\n");
                        break;
        
                    default:
                        printf("Unknow error\n");
                        break;
                }
            } else {
                status_execute = ERROR;
            }

        } else {
            status_execute = ERROR;
        }
    }

    return status_execute;
}

/**
 * @brief Функция для получения данных JSON структуры по названию поля
 * 
 * @param data_json - указатель на структуру JSON
 * @param field     - указатель на название числового поля JSON
 * @param value     - указатель на переменную, куда положить результат
 * @return статус выполнения программы
 */
static error_t json_parsing ( const json_t *data_json, const char *field, int *value )
{
    error_t status_execute = ERROR_NO;
    json_int_t value_temp = 0;

    if ( data_json != NULL ) {
        json_t *object_json = json_object_get(data_json, field);
        if ( json_is_integer(object_json) ) {
            value_temp = json_integer_value(object_json);
            /* Проверка выхода числа за границу 32 бит */
            if ( value_temp & ~((json_int_t) 0x7FFFFFFF) ) {
                status_execute = ERROR;
            } else {
                *value = (int) value_temp;
            }
        } else {
            status_execute = ERROR;
        }
    } else {
        status_execute = ERROR;
    }

    return status_execute;
}

/**
 * @brief Функция обработки принятых данных от сервера
 * 
 * @param data         - принятые данные
 * @param element_size - размер одной единицы данных
 * @param data_numb    - количество принятых данных
 * @param buffer_p     - указатель на массив для записи данных
 * @return статус выполнения программы
 */
static size_t response_receive(
    char *data,
    size_t element_size,
    size_t data_numb,
    void *buffer_p
) {
    size_t status_execute = data_numb;
    buffer_t *buffer_user = buffer_p;

    if ( (BUFFER_REPLY_MAX - buffer_user->data_size) > data_numb ) {
        for ( size_t i = 0U; i < data_numb; i++ ) {
            *(buffer_user->data + i +  buffer_user->data_size) = *(data + i);
        }
        buffer_user->data_size += data_numb;
    } else {
        status_execute = 0;
    }

    return status_execute;
}

/**
 * @brief Функция отправки запроса серверу и обработки ответа
 * 
 * @param ip           - IP сервера
 * @param port         - порт сервера
 * @param type_request - тип запроса
 * @param delta_p      - величина прибавки (для запроса типа POST)
 * @return статус выполнения программы
 */
CURLcode request_formation(
    const char* ip,
    uint32_t port,
    const char *type_request,
    const uint32_t delta_p )
{
    CURLcode status_execute = CURLE_OK;
    long int status_http = 0L;
    buffer_t buffer = {0};
    char request[48];
    char response[48];
    CURL *http_request;
    struct curl_slist *headers = NULL;

    do {
        /* Настройка запроса */
        http_request = curl_easy_init();
        if ( http_request == NULL ) {
            status_execute = CURLE_FAILED_INIT;
            break;
        }
        
        /* Запрос GET */
        if ( strcmp(type_request, "GET") == 0 ) {
            
            status_execute = curl_easy_setopt(http_request, CURLOPT_HTTPGET, 1L);
            CYCLE_BREAK(status_execute);
            snprintf(request, sizeof(request), "http://%s:%u/counter", ip, port);
            status_execute = curl_easy_setopt(http_request, CURLOPT_URL, request);
            CYCLE_BREAK(status_execute);

        /* Запрос POST */
        } else if ( strcmp(type_request, "POST") == 0 ) {

            status_execute = curl_easy_setopt(http_request, CURLOPT_POST, 1L);
            CYCLE_BREAK(status_execute);
            snprintf(request, sizeof(request), "http://%s:%u/counter/increments", ip, port);
            status_execute = curl_easy_setopt(http_request, CURLOPT_URL, request);
            CYCLE_BREAK(status_execute);
            
            /* Формирование данных запроса */
            snprintf(response, sizeof(response),
            "{\"delta\":%d}\n", delta_p);
            status_execute = curl_easy_setopt(http_request, CURLOPT_POSTFIELDS, response);
            CYCLE_BREAK(status_execute);

            /* Формирование заголовков запроса */
            headers = curl_slist_append(headers, "Content-Type: application/json");
            if (headers == NULL) {
                status_execute = CURLE_OUT_OF_MEMORY;
                break;
            }
            status_execute = curl_easy_setopt(http_request, CURLOPT_HTTPHEADER, headers);
            CYCLE_BREAK(status_execute);

        /* Неизвестный запрос */
        } else {
            status_execute = CURLE_FAILED_INIT;
        }

        status_execute = curl_easy_setopt(http_request, CURLOPT_TIMEOUT, 2L);
        CYCLE_BREAK(status_execute);
        status_execute = curl_easy_setopt(http_request, CURLOPT_WRITEFUNCTION, response_receive);
        CYCLE_BREAK(status_execute);
        status_execute = curl_easy_setopt(http_request, CURLOPT_WRITEDATA, &buffer);
        CYCLE_BREAK(status_execute);

        /* Отправка запроса */
        if ( (status_execute = curl_easy_perform(http_request)) == CURLE_OK ) {
            buffer.data[buffer.data_size] = '\0';
            status_execute = curl_easy_getinfo(http_request, CURLINFO_RESPONSE_CODE, &status_http);
            CYCLE_BREAK(status_execute);

            printf("HTTP %ld\n", status_http);

            /* Статус обработки запроса сервером */
            switch ( status_http ) {
                case 200:

                    /* Получение необходимых данных из JSON формата */
                    int value = 0;
                    int version = 0;
                    json_t *data_json = json_loadb(buffer.data, buffer.data_size, 0, NULL);
                    status_execute = json_parsing(data_json, "value", &value);
                    if ( status_execute != ERROR_NO ) {
                        json_decref(data_json);
                        break;
                    }
                    status_execute = json_parsing(data_json, "version", &version);
                    json_decref(data_json);
                    CYCLE_BREAK(status_execute);

                    /* Вывод информации в терминал */
                    if ( strcmp(type_request, "GET") == 0 ) {
                        printf("GET  {\"value\":%d,\"version\":%d}\n", value, version);
                    } else if ( strcmp(type_request, "POST") == 0 ) {
                        printf("POST {\"delta\":%u,\"value\":%d,\"version\":%d}\n", delta_p, value, version);
                    }
                    break;

                case 400:
                    printf("Server reject request\n");
                    status_execute = CURLE_HTTP_RETURNED_ERROR;
                    break;

                case 500:
                    printf("Server error\n");
                    status_execute = CURLE_HTTP_RETURNED_ERROR;
                    break;
            
                default:
                    printf("Unknow HTTP status\n");
                    status_execute = CURLE_HTTP_RETURNED_ERROR;
                    break;
            }
            CYCLE_BREAK(status_execute);
        } else {
            if ( status_execute == CURLE_OPERATION_TIMEDOUT ) {
                printf("HTTP timeout\n");
            } else if ( status_execute == CURLE_COULDNT_CONNECT ) {
                printf("HTTP connect failed\n");
            }
        }
    } while ( 0 );

    if (status_execute != CURLE_OK) {
        printf("Request processing failed\n");
    }

    /* Освобождение памяти */
    curl_easy_cleanup(http_request);
    curl_slist_free_all(headers);

    return status_execute;
}