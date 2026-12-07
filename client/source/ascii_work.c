#include "ascii_work.h"
#include <stdio.h>

/**
 * @brief Функция возврата значения ASCII кода
 *
 * @param char_p - символ для перевода в ASCII
 * @return значение в десятичном виде
 */
int dec_from_ascii( const int symbol_p )
{
    int value = 0;

    switch ( symbol_p ) {
        case '0': value = 0; break;
        case '1': value = 1; break;
        case '2': value = 2; break;
        case '3': value = 3; break;
        case '4': value = 4; break;
        case '5': value = 5; break;
        case '6': value = 6; break;
        case '7': value = 7; break;
        case '8': value = 8; break;
        case '9': value = 9; break;
        case EOF: value = EOF; break;
        default:  value = ERROR_READ_CONSOLE;
    }

    return value;
}

/**
 * @brief Подпрограмма переводит строку в десятичный ASCII код
 *
 * @param char_array   - массив символов
 * @param return_value - адрес, куда положить итоговое значение
 * @return статус выполнения программы
 */
error_t dec_from_string( const char * char_array, unsigned int * return_value )
{
    error_t status_execute = ERROR_NO;
    unsigned int value = 0U;
    int i = 0;
    char char_temp = 0;

    /* Проверка начальных условий */
    if ( *(char_array) == '\0' ) {
        status_execute = ERROR;
    }
    if ( status_execute != ERROR_NO ) {
        return status_execute;
    }

    do {
        char_temp = *(char_array + i++);
        unsigned int value_temp = 0U;
        switch ( char_temp ) {
            case '0' : value_temp = 0U; break;
            case '1' : value_temp = 1U; break;
            case '2' : value_temp = 2U; break;
            case '3' : value_temp = 3U; break;
            case '4' : value_temp = 4U; break;
            case '5' : value_temp = 5U; break;
            case '6' : value_temp = 6U; break;
            case '7' : value_temp = 7U; break;
            case '8' : value_temp = 8U; break;
            case '9' : value_temp = 9U; break;
            case '\0': continue;
            default:  status_execute = ERROR; break;
        }
        if ( (status_execute == ERROR_NO) && (value < 429496729U) ) {
            value = (value * 10U) + value_temp;
        } else {
            status_execute = ERROR;
            break;
        }
    } while ( char_temp != '\0' );

    if ( status_execute == ERROR_NO ){
        *return_value = value;
    }

    return status_execute;
}

/**
 * @brief Функция возврата принятой строки символов
 *        в ASCII коде в десятичном формате
 * 
 * @param value_ascii - адрес переменной, для записи результата
 * @return статус выполнения программы:
 *         EOP                - завершение чтения
 *         ERROR_READ_CONSOLE - ошибка чтения
 */
int scanf_ascii ( int * value_ascii )
{

    int read_status = 0;
    int symbol_read = 0;
    int value_ascii_temp = 0;

    while ( (symbol_read = getchar()) != '\n' ) {
        symbol_read = dec_from_ascii(symbol_read);
        if ( symbol_read == EOF ) {
            read_status = EOF;
            break;
        }
        if ( symbol_read == ERROR_READ_CONSOLE ) {
            read_status = ERROR_READ_CONSOLE;
            continue;
        }
        value_ascii_temp = (value_ascii_temp * 10) + symbol_read;
        if ( value_ascii_temp > 214748363 ) {
            read_status = ERROR_READ_CONSOLE;
            value_ascii_temp = 0;
            continue;
        }
    }
    if ( read_status == 0 ) {
        *value_ascii = value_ascii_temp;
    }

    return read_status;
}