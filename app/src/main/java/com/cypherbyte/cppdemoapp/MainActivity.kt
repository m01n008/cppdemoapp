package com.cypherbyte.cppdemoapp

import android.content.Intent
import android.os.Bundle
import androidx.appcompat.app.AppCompatActivity
import android.widget.Button

class MainActivity : AppCompatActivity() {
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        setContentView(R.layout.activity_main)

        findViewById<Button>(R.id.buttonScreen2).setOnClickListener {
            startActivity(Intent(this, Screen2::class.java))
        }
        findViewById<Button>(R.id.buttonScreen3).setOnClickListener {
            startActivity(Intent(this, Screen3::class.java))
        }
    }
}
