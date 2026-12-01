package hu.desnull.aoc2026.p01

fun main() {
  var m = HashMap<Int, Int>()
  generateSequence { readlnOrNull() }.map{ it.toInt() }.forEach {
    m[it] = m.getOrDefault(it, 0).inc()
  }
  val sorted = m.entries.sortedBy{ it.value }.map{ it.key }
  val res1 = sorted.reversed().take(3).reduce{a, b -> a * b}
  val res2 = sorted.take(3).reduce{a, b -> a  * b}
  println("1: $res1")
  println("2: $res2")
}
