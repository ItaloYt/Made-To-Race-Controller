package game.italo.madetoracecontroller

class Client {
    init {
        System.loadLibrary("client")
    }

    external fun init()
    external fun update()
    external fun deinit()
    external fun close();

    class GeneralException : Exception()
}