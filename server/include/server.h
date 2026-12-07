#ifndef SERVER_H
#define SERVER_H

#include <microhttpd.h>
#include <stddef.h>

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
);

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
);

#endif