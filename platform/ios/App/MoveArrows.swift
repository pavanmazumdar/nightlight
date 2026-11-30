import SpriteKit

/// The left/right chevrons that appear under the thumb, then fade a while after release.
final class MoveArrows: SKNode {
    private static let spread: CGFloat = 40  // from the middle of the pair to each chevron, in points
    private var shown = false

    override init() {
        super.init()
        for way: CGFloat in [-1, 1] {
            let path = CGMutablePath()
            path.addLines(between: [CGPoint(x: -way * 6, y: 14), CGPoint(x: way * 8, y: 0),
                                    CGPoint(x: -way * 6, y: -14)])
            let chevron = SKShapeNode(path: path)
            chevron.strokeColor = UIColor(white: 1, alpha: 0.6)
            chevron.lineWidth = 4
            chevron.position.x = way * Self.spread
            addChild(chevron)
        }
        alpha = 0
    }

    required init?(coder: NSCoder) { fatalError() }

    /// `scene` has its origin at the top left, like touch points with y negated.
    func show(_ mover: NLMover) {
        if mover.visible {
            removeAllActions()
            alpha = 1
            position = CGPoint(x: CGFloat(mover.x), y: -CGFloat(mover.y))
        } else if shown {
            run(.fadeOut(withDuration: 0.25))
        }
        shown = mover.visible
    }
}
