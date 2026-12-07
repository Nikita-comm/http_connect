#ifndef SERVER_H
#define SERVER_H

#include <microhttpd.h>
#include <stddef.h>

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