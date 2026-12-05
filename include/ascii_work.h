#ifndef ASCII_WORK_H
#define ASCII_WORK_H

#include "os_dev.h"

/**
 * @brief Функция возврата значения ASCII кода
 *
 * @param char_p - символ для перевода в ASCII
 * @return значение в десятичном виде
 */
int dec_from_ascii( const int symbol_p );

/**
 * @brief Подпрограмма переводит строку в десятичный ASCII код
 *
 * @param char_array   - массив символов
 * @param return_value - адрес, куда положить итоговое значение
 * @return статус выполнения программы
 */
error_t dec_from_string( const char * char_array, unsigned int * return_value );

/**
 * @brief Функция возврата принятой строки символов
 *        в ASCII коде в десятичном формате
 * 
 * @param value_ascii - адрес переменной, для записи результата
 * @return статус выполнения программы:
 *         EOP                - завершение чтения
 *         ERROR_READ_CONSOLE - ошибка чтения
 */
int scanf_ascii ( int * value_ascii );

#endif