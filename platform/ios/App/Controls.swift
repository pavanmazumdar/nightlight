import GameController

/// Hardware keyboard and game controllers, as core input bits.
struct Controls {
    private enum Bit {
        static let up: UInt8 = 1, down: UInt8 = 2, left: UInt8 = 4, right: UInt8 = 8
        static let a: UInt8 = 16, b: UInt8 = 32, x: UInt8 = 64, y: UInt8 = 128
    }

    private static let keys: [(GCKeyCode, UInt8)] = [
        (.upArrow, Bit.up), (.downArrow, Bit.down), (.leftArrow, Bit.left), (.rightArrow, Bit.right),
        (.keyZ, Bit.a), (.keyX, Bit.b), (.keyA, Bit.x), (.keyS, Bit.y),
    ]
    private static let stickThreshold: Float = 0.3

    private var speedKeyDown = false
    private var calm = false

    mutating func held() -> UInt8 {
        var bits: UInt8 = 0
        if let keyboard = GCKeyboard.coalesced?.keyboardInput {
            for (key, bit) in Self.keys where keyboard.button(forKeyCode: key)?.isPressed == true {
                bits |= bit
            }
            toggleSpeed(keyboard.button(forKeyCode: .keyT)?.isPressed == true)
        }
        for controller in GCController.controllers() {
            guard let pad = controller.extendedGamepad else { continue }
            let stick = pad.leftThumbstick, t = Self.stickThreshold
            let buttons: [(Bool, UInt8)] = [
                (pad.dpad.up.isPressed || stick.yAxis.value > t, Bit.up),
                (pad.dpad.down.isPressed || stick.yAxis.value < -t, Bit.down),
                (pad.dpad.left.isPressed || stick.xAxis.value < -t, Bit.left),
                (pad.dpad.right.isPressed || stick.xAxis.value > t, Bit.right),
                (pad.buttonA.isPressed, Bit.a), (pad.buttonB.isPressed, Bit.b),
                (pad.buttonX.isPressed, Bit.x), (pad.buttonY.isPressed, Bit.y),
            ]
            for (pressed, bit) in buttons where pressed { bits |= bit }
        }
        return bits
    }

    /// Test key T switches between the two animation speeds, until there is a settings menu.
    private mutating func toggleSpeed(_ down: Bool) {
        if down && !speedKeyDown {
            calm.toggle()
            nl_set_calm_animation(calm)
        }
        speedKeyDown = down
    }
}
