#include <jni.h>

#include "client.h"
#include "gyroscope.h"
#include "socket.h"

JNIEXPORT void JNICALL Java_game_italo_madetoracecontroller_Client_deinit(JNIEnv *env, jobject thiz) {
    client_deinit();
    gyroscope_deinit();
}

JNIEXPORT void JNICALL Java_game_italo_madetoracecontroller_Client_init(JNIEnv *env, jobject thiz) {
    if (gyroscope_init()) {
        throw_general(env);

        return;
    }

    if (client_init()) {
        gyroscope_deinit();

        throw_general(env);

        return;
    }
}

JNIEXPORT void JNICALL Java_game_italo_madetoracecontroller_Client_update(JNIEnv *env, jobject thiz) {
    int status;

    while(true) {
        status = ALooper_pollOnce(0, NULL, NULL, NULL);

        if (status == ALOOPER_POLL_ERROR) {
            Java_game_italo_madetoracecontroller_Client_deinit(env, thiz);

            throw_general(env);

            return;
        }

        if (status == ALOOPER_POLL_TIMEOUT) break;
    }

    if (client_update()) {
        throw_general(env);

        return;
    }
}

JNIEXPORT void JNICALL Java_game_italo_madetoracecontroller_Client_close(JNIEnv *env, jobject thiz) {

}

void throw_general(JNIEnv *env) {
    jclass class = (*env)->FindClass(env, "game/italo/madetoracecontroller/Client$GeneralException");
    (void) (*env)->Throw(env, class);
    (*env)->DeleteLocalRef(env, class);
}