#include <sys/socket.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#include "comm.h"
#include "client.h"
#include "socket.h"

socket_t client;

bool client_init() {
    client.handle = socket(AF_INET, SOCK_DGRAM | SOCK_NONBLOCK, 0);

    if (client.handle == -1) {
        log_error("Failed to create datagram socket: %s", strerror(errno));

        return true;
    }

    if (setsockopt(client.handle, SOL_SOCKET, SO_BROADCAST, &(int) { 1 }, sizeof(int)) == -1){
        log_error("Failed to set socket broadcast: %s", strerror(errno));

        client_deinit();

        return true;
    }

    return false;
}

void client_deinit() {
    if (client.handle > -1) {
        (void) close(client.handle);
        
        client.handle = -1;
    }
}

bool client_update() {
    static char buffer[BUFFER_SIZE];
    static struct sockaddr_in address = {0};

    int status = recvfrom(client.handle, buffer, BUFFER_SIZE, 0, (struct sockaddr *) &address, &(socklen_t) { sizeof(address) });

    if (status == -1 && errno != EAGAIN) {
        log_error("Failed to receive packet: %s", strerror(errno));

        return true;
    }

    if (status > 0) {
        switch (buffer[0]) {
            case PACKET_TYPE_CONNECT:
                if (process_connect_packet(&client, &address, (const connect_packet_t *) buffer)) {
                    log_error("Failed to process connect packet");

                    return true;
                }

                break;

            default:
                log_error("Unknown packet type: %x", buffer[0]);

                return true;
        }
    }

    if (!client.connected && send_connect_packet(&client, (connect_packet_t *) buffer)) {
        log_error("Failed to send connect packet");

        return true;
    }

    if (client.connected) {
        log_info("Connected");
    }

    return false;
}