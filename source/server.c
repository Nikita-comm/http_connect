#include "server.h"

#define DELTA_MAX ( 100 )
#define DELTA_MIN ( 1 )

static int value = 0;
static int version = 0;


/**
 * @brief Функция суммирования значения счётчика
 *        с показанием пользователя
 * 
 * @param delta_p - показание пользователя для прибавки
 * @return статус выполнения программы:
 *         ERROR_NO - без ошибок
 *         ERROR    - с ошибками
 */
error_t value_add ( int delta_p )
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