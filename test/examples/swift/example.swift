// Swift example
import Foundation

/// Doc comment for Calculator.
public final class Calculator {
    private let name: String

    @available(macOS 13, *)
    public func compute(values: [Int]) -> Int {
        var total = 0
        for (index, value) in values.enumerated() {
            total += value * index
        }
        return max(total, 0)
    }

    public var label: String {
        return "calc:\(name)"
    }

    static let version = 42
}

enum Color {
    case red, green, blue
}

protocol Greeter {
    func greet() -> String
}

struct Point: Greeter {
    var x: Double = 0
    func greet() -> String { "hi \(x)" }
}

let calc = Calculator()
let prices = [1, 2, 3]
print("\(calc.label) total=${calc.compute(values: prices)}")
let pattern = #/[\w]+/#
let text = """
    multiline
    string
    """
