#include <stdio.h>
#include "server.h"

/**
 * @brief Подпрограмма возвращает значение десятичном виде из ASCII кода
 *
 * @param[in] char_p - символ
 * @return Значение в десятичном виде
 */
int dec_from_ascii( const int symbol_p )
{
    int value = -10;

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
        default: break;
    }

    return value;
}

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
        if ( symbol_read == -10 ) {
            read_status = -10;
            continue;
        }
        value_ascii_temp = (value_ascii_temp * 10) + symbol_read;
        if ( value_ascii_temp > 214748363 ) {
            read_status = -10;
            value_ascii_temp = 0;
            continue;
        }
    }
    if ( read_status == 0 ) {
        *value_ascii = value_ascii_temp;
    }

    return read_status;
}

int main( void )
{
    int delta = 0;
    int scanf_ascii_status = 0;

    while ( 1U ) {
        printf("delta = ");
        
        scanf_ascii_status = scanf_ascii(&delta);
        if ( scanf_ascii_status == EOF ) {
            break;
        } else if ( scanf_ascii_status == -10 ) {
            printf("Incorrect delta\n");
            continue;
        }

        if ( (delta < 1) || (delta > 100) ) {
            printf("Incorrect delta\n");
            continue;
        }

        value_add(delta);
        printf("{\"value\":%d,\"version\":%d}\n", value_get(), version_get());
    }  
}