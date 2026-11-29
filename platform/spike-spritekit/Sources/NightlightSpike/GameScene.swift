// THROWAWAY spike (story #16). UNTESTED. Shared by the macOS app and an iOS Xcode project.
import GameController
import SpriteKit
import NLCore

final class GameScene: SKScene {
    private let tile: CGFloat = 24
    private let step = 1.0 / 60.0
    private var last: TimeInterval = 0
    private var acc = 0.0
    private let player = SKSpriteNode(color: SKColor(red: 0.59, green: 0.55, blue: 0.43, alpha: 1), size: .zero)

    override func didMove(to view: SKView) {
        size = CGSize(width: tile * 16, height: tile * 16)
        anchorPoint = CGPoint(x: 0, y: 1)  // +y down, like the core
        backgroundColor = SKColor(red: 0.08, green: 0.09, blue: 0.15, alpha: 1)
        nl_reset(1)
        for y in 0..<16 { for x in 0..<16 {
            let t = nl_tile(Int32(x), Int32(y))
            if t == 0 { continue }
            let n = SKSpriteNode(color: SKColor(red: 0.2, green: 0.24, blue: 0.33, alpha: 1),
                                 size: CGSize(width: tile, height: t == 2 ? tile / 4 : tile))
            n.anchorPoint = CGPoint(x: 0, y: 1)
            n.position = CGPoint(x: CGFloat(x) * tile, y: -CGFloat(y) * tile)
            addChild(n)
        } }
        player.anchorPoint = CGPoint(x: 0, y: 1)
        addChild(player)
    }

    private func keys() -> UInt8 {
        guard let k = GCKeyboard.coalesced?.keyboardInput else { return 0 }
        let map: [(GCKeyCode, UInt8)] = [(.upArrow, 1), (.downArrow, 2), (.leftArrow, 4), (.rightArrow, 8),
                                         (.keyZ, 16), (.keyX, 32), (.keyA, 64), (.keyS, 128)]
        return map.reduce(0) { $0 | ((k.button(forKeyCode: $1.0)?.isPressed ?? false) ? $1.1 : 0) }
    }

    override func update(_ currentTime: TimeInterval) {
        if last == 0 { last = currentTime }
        acc = min(acc + currentTime - last, 5 * step)
        last = currentTime
        while acc >= step { nl_step(keys()); acc -= step }
        let r = nl_player()
        player.size = CGSize(width: CGFloat(r.w) * tile, height: CGFloat(r.h) * tile)
        player.position = CGPoint(x: CGFloat(r.x) * tile, y: -CGFloat(r.y) * tile)
    }
}
