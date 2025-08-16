#ifndef SOCKET_H
#define SOCKET_H

#include <stdbool.h>

#include "comm.h"

extern socket_t client;

bool client_init();
void client_deinit();
bool client_update();

#endif