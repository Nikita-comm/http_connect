#ifndef CLIENT_H
#define CLIENT_H

#include <stdint.h>
#include <curl/curl.h>
#include "os_dev.h"

/**
 * @brief Функция отправки ping запроса
 * 
 * @param ip - IP сервера
 * @return статус выполнения программы
 */
error_t ping_request( const char* ip );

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
    const uint32_t delta_p );

#endif