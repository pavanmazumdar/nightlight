import SpriteKit

/// Draws the 320x180 view at a whole-number scale and drives the game from the display.
final class GameScene: SKScene {
    private static let view = CGSize(width: 320, height: 180)
    // The sky's top band; fills the bars around the view.
    private static let sky = UIColor(red: 236 / 255, green: 192 / 255, blue: 191 / 255, alpha: 1)
    // Back to front, with the share of the camera's sideways speed each moves at.
    private static let layers: [(String, CGFloat)] = [("far", 0.2), ("near", 0.5), ("trees", 0.8)]

    #if DEBUG
    static var easyJump = UserDefaults.standard.bool(forKey: "easyJump") {
        didSet {
            UserDefaults.standard.set(easyJump, forKey: "easyJump")
            nl_set_easy_jump(easyJump)
        }
    }
    #endif

    private let screen = SKNode()  // the view's pixels, origin top left
    private let level = LevelNode()
    private let arrows = MoveArrows()
    private var backgrounds: [[SKSpriteNode]] = []
    private var bars: [SKSpriteNode] = []
    private var controls = Controls()

    override init() {
        super.init(size: Self.view)
        scaleMode = .resizeFill
        anchorPoint = CGPoint(x: 0, y: 1)
        backgroundColor = Self.sky
        addChild(screen)
        #if DEBUG
        nl_set_easy_jump(Self.easyJump)
        #endif
        for (i, layer) in Self.layers.enumerated() {
            let texture = Art.required("world1_bg_\(layer.0)_01")
            backgrounds.append((0..<2).map { _ in
                let node = SKSpriteNode(texture: texture)
                node.anchorPoint = CGPoint(x: 0, y: 1)
                node.zPosition = CGFloat(i) - 10
                screen.addChild(node)
                return node
            })
        }
        screen.addChild(level)
        bars = (0..<4).map { _ in
            let bar = SKSpriteNode(color: Self.sky, size: .zero)
            bar.anchorPoint = CGPoint(x: 0, y: 1)
            bar.zPosition = 50
            screen.addChild(bar)
            return bar
        }
        arrows.zPosition = 100
        addChild(arrows)
    }

    required init?(coder: NSCoder) { fatalError() }

    override func didChangeSize(_ oldSize: CGSize) { layout() }
    override func didMove(to view: SKView) { layout() }

    private func layout() {
        let density = view?.window?.screen.scale ?? view?.traitCollection.displayScale ?? 1
        let pixels = CGSize(width: size.width * density, height: size.height * density)
        let zoom = max(1, min(pixels.width / Self.view.width, pixels.height / Self.view.height).rounded(.down))
        let left = ((pixels.width - Self.view.width * zoom) / 2).rounded(.down)
        let top = ((pixels.height - Self.view.height * zoom) / 2).rounded(.down)
        screen.setScale(zoom / density)
        screen.position = CGPoint(x: left / density, y: -top / density)

        // Cover whatever lies outside the view, in view pixels.
        let w = Self.view.width, h = Self.view.height, far: CGFloat = 2000
        let frames = [
            CGRect(x: -far, y: far, width: far, height: h + 2 * far),
            CGRect(x: w, y: far, width: far, height: h + 2 * far),
            CGRect(x: 0, y: far, width: w, height: far),
            CGRect(x: 0, y: -h, width: w, height: far),
        ]
        for (bar, frame) in zip(bars, frames) {
            bar.position = frame.origin
            bar.size = frame.size
        }
    }

    override func update(_ currentTime: TimeInterval) {
        nl_advance(currentTime, controls.held())
        let camera = nl_camera()
        let x = (CGFloat(camera.x) * LevelNode.tile).rounded(.down)
        let y = (CGFloat(camera.y) * LevelNode.tile).rounded(.down)
        level.position = CGPoint(x: -x, y: y)
        for (nodes, layer) in zip(backgrounds, Self.layers) {
            let offset = (x * layer.1).rounded(.down).truncatingRemainder(dividingBy: Self.view.width)
            for (i, node) in nodes.enumerated() {
                node.position = CGPoint(x: CGFloat(i) * Self.view.width - offset, y: 0)
            }
        }
        level.refresh()
        arrows.show(nl_mover())
    }

    // Touches, in view points with y down.
    override func touchesBegan(_ touches: Set<UITouch>, with event: UIEvent?) {
        #if DEBUG
        // Spike #42: three fingers down switch the jump timing; a heavy tap means easy, a light one current.
        if (event?.allTouches?.count ?? 0) >= 3 {
            Self.easyJump.toggle()
            UIImpactFeedbackGenerator(style: Self.easyJump ? .heavy : .light).impactOccurred()
            return
        }
        #endif
        for touch in touches {
            let p = touch.location(in: view)
            nl_touch_began(id(touch), Float(p.x), Float(p.y), Float(size.width))
        }
    }

    override func touchesMoved(_ touches: Set<UITouch>, with event: UIEvent?) {
        for touch in touches {
            let p = touch.location(in: view)
            nl_touch_moved(id(touch), Float(p.x), Float(p.y))
        }
    }

    override func touchesEnded(_ touches: Set<UITouch>, with event: UIEvent?) {
        for touch in touches { nl_touch_ended(id(touch)) }
    }

    override func touchesCancelled(_ touches: Set<UITouch>, with event: UIEvent?) {
        touchesEnded(touches, with: event)
    }

    private func id(_ touch: UITouch) -> Int32 { Int32(truncatingIfNeeded: ObjectIdentifier(touch).hashValue) }
}
