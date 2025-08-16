#include <android/sensor.h>

#include <unistd.h>
#include <assert.h>

#include "client.h"
#include "gyroscope.h"

gyroscope_t gyro;

int gyroscope_callback(int fd, int events, void *data);

bool gyroscope_init() {
//    gyro.manager = ASensorManager_getInstanceForPackage("game.italo.madetoracecontroller");
    gyro.manager = ASensorManager_getInstance();
    if (gyro.manager == NULL) {
        log_error("Failed to get sensor manager");

        return true;
    }

    gyro.sensor = ASensorManager_getDefaultSensor(gyro.manager, ASENSOR_TYPE_GYROSCOPE);
    if (gyro.sensor == NULL) {
        log_error("Failed to get gyroscope sensor");

        return true;
    }

    gyro.looper = ALooper_prepare(0);
    if (gyro.looper == NULL) {
        log_error("Failed to prepare looper");

        return true;
    }

    gyro.queue = ASensorManager_createEventQueue(gyro.manager, gyro.looper, ALOOPER_POLL_CALLBACK, gyroscope_callback, NULL);
    if (gyro.queue == NULL) {
        log_error("Failed to create event queue");

        return true;
    }

    if (ASensorEventQueue_enableSensor(gyro.queue, gyro.sensor) != 0) {
        log_error("Failed to enable gyroscope sensor");

        gyroscope_deinit();

        return true;
    }

    int delay = ASensor_getMinDelay(gyro.sensor);
    log_info("Gyroscope delay: %d", delay);

    if (ASensorEventQueue_setEventRate(gyro.queue, gyro.sensor, delay) != 0) {
        log_error("Failed to set gyroscope event rate");

        gyroscope_deinit();

        return true;
    }
}

void gyroscope_deinit() {
    if (gyro.queue != NULL) {
        ASensorManager_destroyEventQueue(gyro.manager, gyro.queue);

        gyro.queue = NULL;
    }
}

int gyroscope_callback(int fd, int events, void *data) {
    ASensorEvent event;

    while(true) {
        int status = ASensorEventQueue_getEvents(gyro.queue, &event, 1);
        if (status < 0) return 0;
        if (status == 0) break;
        if (event.type != ASENSOR_TYPE_GYROSCOPE) continue;

        gyro.vector[0] = event.gyro.v[0];
        gyro.vector[1] = event.gyro.v[1];
        gyro.vector[2] = event.gyro.v[2];
    }

    return 1;
}