package com.proxt.modmenu

object NativeBridge {

    init {
        System.loadLibrary("proxtmenu")
    }

    external fun init()
    external fun setAimbot(enabled: Boolean)
    external fun setDodge(enabled: Boolean)
    external fun setInstantStick(enabled: Boolean)
    external fun setFpsUnlock(enabled: Boolean)
    external fun setEsp(enabled: Boolean)
    external fun setZeroDelay(enabled: Boolean)
    external fun setFov(value: Float)
}
