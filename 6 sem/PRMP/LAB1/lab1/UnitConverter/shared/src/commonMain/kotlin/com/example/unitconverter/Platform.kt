package com.example.unitconverter

interface Platform {
    val name: String
}

expect fun getPlatform(): Platform