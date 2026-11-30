import SpriteKit

/// The left/right chevrons shown under the thumb; they fade on release.
final class MoveArrows: SKNode {
    private static let spread: CGFloat = 28  // from the thumb to each chevron's middle, in points
    private var shown = false

    override init() {
        super.init()
        for way: CGFloat in [-1, 1] {
            let path = CGMutablePath()
            path.addLines(between: [CGPoint(x: -way * 6, y: 14), CGPoint(x: way * 8, y: 0),
                                    CGPoint(x: -way * 6, y: -14)])
            let chevron = SKShapeNode(path: path)
            chevron.strokeColor = UIColor(white: 1, alpha: 0.45)
            chevron.lineWidth = 4
            chevron.position.x = way * Self.spread
            addChild(chevron)
        }
        alpha = 0
    }

    required init?(coder: NSCoder) { fatalError() }

    /// `scene` has its origin at the top left, like touch points with y negated.
    func show(_ mover: NLMover) {
        if mover.active {
            removeAllActions()
            alpha = 1
            position = CGPoint(x: CGFloat(mover.x), y: -CGFloat(mover.y))
        } else if shown {
            run(.fadeOut(withDuration: 0.25))
        }
        shown = mover.active
    }
}
