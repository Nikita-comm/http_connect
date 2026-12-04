#include "server.h"

static int value = 0;
static int version = 0;

void value_add ( int delta_p )
{
    value += delta_p;
    version++;
}

int value_get ( void )
{
    return value;
}

int version_get ( void )
{
    return version;
}