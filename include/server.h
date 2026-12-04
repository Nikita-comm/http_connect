#ifndef SERVER_H
#define SERVER_H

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
error_t value_add ( int delta_p );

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

#endif