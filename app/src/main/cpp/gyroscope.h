#ifndef GYROSCOPE_H
#define GYROSCOPE_H

#include <android/sensor.h>

#include <stdbool.h>

struct gyroscope {
    ASensorManager *manager;
    ASensorRef sensor;
    ALooper *looper;
    ASensorEventQueue *queue;

    float vector[3];
};
typedef struct gyroscope gyroscope_t;

extern gyroscope_t gyro;

bool gyroscope_init();
void gyroscope_deinit();

#endif