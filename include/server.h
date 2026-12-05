#ifndef SERVER_H
#define SERVER_H

#include <microhttpd.h>
#include <stddef.h>
#include "os_dev.h"

/**
 * @brief Функция суммирования значения счётчика
 *        с показанием пользователя
 * 
 * @param delta_p - показание пользователя для прибавки
 * @return статус выполнения программы:
 *         ERROR_NO - без ошибок
 *         ERROR    - с ошибками
 */
error_t value_add ( const int delta_p );

/**
 * @brief Функция возврата значения счётчика
 * 
 * @return значение счётчика
 */
int value_get ( void );

/**
 * @brief Функция возврата значения счётчика
 * 
 * @return значение версии счётчика
 */
int version_get ( void );

enum MHD_Result reply (
    void *cls,
    struct MHD_Connection *connection,
    const char *url,
    const char *method,
    const char *version,
    const char *upload_data,
    size_t *upload_data_size,
    void **req_cls
);

#endif