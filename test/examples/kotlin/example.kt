// Kotlin example
package com.example.app

import kotlin.math.max

/** Doc comment for [Calculator]. */
class Calculator(private val name: String) {
    @Deprecated("use compute")
    fun compute(values: List<Int>): Int {
        var total = 0
        for ((index, value) in values.withIndex()) {
            total += value * index
        }
        return max(total, 0)
    }

    val label: String get() = "calc:$name"

    companion object {
        const val VERSION = 42
    }
}

enum class Color { RED, GREEN, BLUE }

interface Greeter {
    fun greet(): String
}

fun main() {
    val calc = Calculator("demo")
    val prices = listOf(1, 2, 3)
    println("${calc.label} total=${calc.compute(prices)}")
    val text = """
        raw string
        second line
    """.trimIndent()
    `backtick name`()
}

fun `backtick name`() = println("tick")

sealed class Result {
    data class Ok(val value: Int) : Result()
    object None : Result()
}
