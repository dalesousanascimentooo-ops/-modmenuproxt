package com.proxt.modmenu

import android.app.Notification
import android.app.NotificationChannel
import android.app.NotificationManager
import android.app.Service
import android.content.Context
import android.content.Intent
import android.graphics.Color
import android.graphics.PixelFormat
import android.os.Build
import android.os.IBinder
import android.view.Gravity
import android.view.MotionEvent
import android.view.View
import android.view.WindowManager
import android.widget.Button
import android.widget.LinearLayout
import android.widget.SeekBar
import android.widget.Switch
import android.widget.TextView

class OverlayService : Service() {

    private lateinit var windowManager: WindowManager
    private var proxButton: TextView? = null
    private var panel: LinearLayout? = null
    private lateinit var paramsButton: WindowManager.LayoutParams
    private lateinit var paramsPanel: WindowManager.LayoutParams

    override fun onCreate() {
        super.onCreate()
        windowManager = getSystemService(Context.WINDOW_SERVICE) as WindowManager
        createProxButton()
        startForegroundNotification()
    }

    private fun createProxButton() {
        proxButton = TextView(this).apply {
            text = "Prox"
            textSize = 13f
            setTextColor(Color.BLACK)
            setPadding(18, 14, 18, 14)
            setBackgroundColor(Color.parseColor("#00FF66"))
            setOnClickListener { togglePanel() }
        }

        paramsButton = WindowManager.LayoutParams(
            WindowManager.LayoutParams.WRAP_CONTENT,
            WindowManager.LayoutParams.WRAP_CONTENT,
            overlayType(),
            WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE,
            PixelFormat.TRANSLUCENT
        ).apply {
            gravity = Gravity.TOP or Gravity.START
            x = 40
            y = 260
        }

        proxButton?.setOnTouchListener(object : View.OnTouchListener {
            private var dx = 0
            private var dy = 0

            override fun onTouch(v: View?, event: MotionEvent?): Boolean {
                event ?: return false
                when (event.action) {
                    MotionEvent.ACTION_DOWN -> {
                        dx = paramsButton.x - event.rawX.toInt()
                        dy = paramsButton.y - event.rawY.toInt()
                        return false
                    }
                    MotionEvent.ACTION_MOVE -> {
                        paramsButton.x = event.rawX.toInt() + dx
                        paramsButton.y = event.rawY.toInt() + dy
                        windowManager.updateViewLayout(proxButton, paramsButton)
                        return true
                    }
                }
                return false
            }
        })

        windowManager.addView(proxButton, paramsButton)
    }

    private fun overlayType(): Int {
        return if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O)
            WindowManager.LayoutParams.TYPE_APPLICATION_OVERLAY
        else
            WindowManager.LayoutParams.TYPE_PHONE
    }

    private fun togglePanel() {
        if (panel != null) {
            windowManager.removeView(panel)
            panel = null
            return
        }

        panel = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setBackgroundColor(Color.parseColor("#E60A120C"))
            setPadding(36, 36, 36, 36)

            addView(TextView(context).apply {
                text = "PROXT MENU"
                textSize = 18f
                setTextColor(Color.parseColor("#00FF66"))
            })

            addView(makeSwitch("Aimbot", "aimbot"))
            addView(makeSwitch("Auto Dodge", "dodge"))
            addView(makeSwitch("Instant Stick", "instant"))
            addView(makeSwitch("FPS Unlock / VSync OFF", "fps"))
            addView(makeSwitch("ESP", "esp"))
            addView(makeSwitch("Ponto Zero (delay)", "zero"))

            addView(TextView(context).apply {
                text = "FOV do Aimbot"
                setTextColor(Color.WHITE)
            })

            addView(SeekBar(context).apply {
                max = 500
                progress = 120
                setOnSeekBarChangeListener(object : SeekBar.OnSeekBarChangeListener {
                    override fun onProgressChanged(s: SeekBar?, value: Int, fromUser: Boolean) {
                        NativeBridge.setFov(value.toFloat())
                    }
                    override fun onStartTrackingTouch(s: SeekBar?) {}
                    override fun onStopTrackingTouch(s: SeekBar?) {}
                })
            })

            addView(Button(context).apply {
                text = "Fechar"
                setOnClickListener { togglePanel() }
            })
        }

        paramsPanel = WindowManager.LayoutParams(
            WindowManager.LayoutParams.WRAP_CONTENT,
            WindowManager.LayoutParams.WRAP_CONTENT,
            overlayType(),
            WindowManager.LayoutParams.FLAG_NOT_FOCUSABLE,
            PixelFormat.TRANSLUCENT
        ).apply {
            gravity = Gravity.CENTER
        }

        windowManager.addView(panel, paramsPanel)
    }

    private fun makeSwitch(label: String, key: String): Switch {
        return Switch(this).apply {
            text = label
            setTextColor(Color.WHITE)
            setOnCheckedChangeListener { _, isChecked ->
                when (key) {
                    "aimbot" -> NativeBridge.setAimbot(isChecked)
                    "dodge" -> NativeBridge.setDodge(isChecked)
                    "instant" -> NativeBridge.setInstantStick(isChecked)
                    "fps" -> NativeBridge.setFpsUnlock(isChecked)
                    "esp" -> NativeBridge.setEsp(isChecked)
                    "zero" -> NativeBridge.setZeroDelay(isChecked)
                }
            }
        }
    }

    private fun startForegroundNotification() {
        val channelId = "proxt"
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.O) {
            val channel = NotificationChannel(
                channelId,
                "ModMenuProxt",
                NotificationManager.IMPORTANCE_LOW
            )
            (getSystemService(NOTIFICATION_SERVICE) as NotificationManager)
                .createNotificationChannel(channel)
        }

        val notification = Notification.Builder(this, channelId)
            .setContentTitle("ModMenuProxt ativo")
            .setContentText("Botão Prox na tela")
            .setSmallIcon(android.R.drawable.ic_menu_info_details)
            .build()

        startForeground(1, notification)
    }

    override fun onDestroy() {
        proxButton?.let { windowManager.removeView(it) }
        panel?.let { windowManager.removeView(it) }
        super.onDestroy()
    }

    override fun onBind(intent: Intent?): IBinder? = null
}
