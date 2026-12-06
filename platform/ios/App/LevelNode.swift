import SpriteKit

/// The level and everything in it, in level pixels with y negated.
final class LevelNode: SKNode {
    static let tile: CGFloat = 16

    private let heroFrames: [[SKTexture]] = ["idle", "run", "jump", "fall", "land", "hurt"]
        .map { Art.frames("world1_hero_" + $0) }
    private let walk = Art.frames("world1_enemy_smalldino_walk")
    private let spin = Art.frames("world1_pickup_coin")

    private let checkpointOff = Art.required("world1_tile_checkpoint_off_01")
    private let checkpointOn = Art.required("world1_tile_checkpoint_on_01")

    private let hero = SKSpriteNode()
    private var checkpoints: [SKSpriteNode] = []
    private var enemies: [SKSpriteNode] = []
    private var coins: [SKSpriteNode] = []

    override init() {
        super.init()
        addTiles()
        let exit = nl_exit()
        for row in 0..<Int(exit.h) { addTile("world1_tile_exit_01", Int(exit.x), Int(exit.y) + row) }
        for i in 0..<nl_checkpoint_count() {
            let box = nl_checkpoint(i).box  // 16x32; the one-tile art stands at the bottom
            let node = SKSpriteNode(texture: checkpointOff)
            node.anchorPoint = CGPoint(x: 0.5, y: 0)
            node.position = feet(box)
            node.zPosition = 1
            addChild(node)
            checkpoints.append(node)
        }
        for _ in 0..<nl_coin_count() { coins.append(sprite(z: 2)) }
        for _ in 0..<nl_enemy_capacity() { enemies.append(sprite(z: 3)) }
        hero.zPosition = 4
        addChild(hero)
        for node in enemies + [hero] { node.anchorPoint = CGPoint(x: 0.5, y: 0) }
    }

    required init?(coder: NSCoder) { fatalError() }

    func refresh() {
        let player = nl_player()
        let pose = Int(player.pose.rawValue)
        let loop: NLLoop? = player.pose == NLPoseIdle ? NLLoopHeroIdle
            : player.pose == NLPoseRun ? NLLoopHeroRun : nil
        show(frame(heroFrames[pose], loop), on: hero, at: feet(player.box), facingRight: player.facing_right)

        for (i, node) in enemies.enumerated() {
            let enemy = nl_enemy(Int32(i))
            node.isHidden = !enemy.active
            if !enemy.active { continue }
            let texture = frame(walk, NLLoopDinoWalk)
            show(texture, on: node, at: feet(enemy.box), facingRight: enemy.facing_right)
            // Stomped: squashed flat, easing back to normal over the pause.
            let squash = CGFloat(enemy.stomp)
            node.yScale = 1 - 0.4 * squash
            node.xScale *= 1 + 0.2 * squash
        }

        for (i, node) in checkpoints.enumerated() {
            node.texture = nl_checkpoint(Int32(i)).active ? checkpointOn : checkpointOff
        }

        let coinFrame = frame(spin, NLLoopCoinSpin)
        for (i, node) in coins.enumerated() {
            let coin = nl_coin(Int32(i))
            node.isHidden = coin.collected
            let box = coin.box
            node.texture = coinFrame
            node.size = coinFrame.size()
            node.position = point(box.x + box.w / 2, box.y + box.h / 2)
        }
    }

    private func frame(_ frames: [SKTexture], _ loop: NLLoop?) -> SKTexture {
        guard let loop else { return frames[0] }
        return frames[Int(nl_frame(loop, Int32(frames.count)))]
    }

    private func show(_ texture: SKTexture, on node: SKSpriteNode, at position: CGPoint, facingRight: Bool) {
        node.texture = texture
        node.size = texture.size()
        node.position = position
        node.xScale = facingRight ? 1 : -1  // the art faces right
    }

    /// Whole level pixels, so sprites stay on the pixel grid.
    private func point(_ x: Float, _ y: Float) -> CGPoint {
        CGPoint(x: (CGFloat(x) * Self.tile).rounded(.down), y: -(CGFloat(y) * Self.tile).rounded(.down))
    }

    private func feet(_ box: NLRect) -> CGPoint { point(box.x + box.w / 2, box.y + box.h) }

    private func sprite(z: CGFloat) -> SKSpriteNode {
        let node = SKSpriteNode()
        node.zPosition = z
        addChild(node)
        return node
    }

    private func addTile(_ name: String, _ x: Int, _ y: Int) {
        guard let texture = Art.texture(name) else { return }
        let node = SKSpriteNode(texture: texture)
        node.anchorPoint = CGPoint(x: 0, y: 1)
        node.position = CGPoint(x: CGFloat(x) * Self.tile, y: -CGFloat(y) * Self.tile)
        node.zPosition = 1
        addChild(node)
    }

    private func addTiles() {
        for y in 0..<nl_height() {
            for x in 0..<nl_width() {
                if let name = tileName(x, y) { addTile("world1_tile_\(name)_01", Int(x), Int(y)) }
            }
        }
    }

    /// Edge and end pieces are picked from the neighbours.
    private func tileName(_ x: Int32, _ y: Int32) -> String? {
        let kind = nl_tile(x, y)
        switch kind {
        case NLTileSolid:
            let left = nl_tile(x - 1, y) == NLTileSolid, right = nl_tile(x + 1, y) == NLTileSolid
            if nl_tile(x, y - 1) != NLTileSolid {
                return !left ? "ground_left" : !right ? "ground_right" : "ground_top"
            }
            return !left ? "ground_side_left" : !right ? "ground_side_right" : "ground_fill"
        case NLTileOneWay:
            if nl_tile(x - 1, y) != kind { return "platform_left" }
            return nl_tile(x + 1, y) != kind ? "platform_right" : "platform_mid"
        case NLTileFloorSpike:
            return "spikes"
        case NLTilePitSpike:
            return "pit_spikes"
        default:
            return nil
        }
    }
}
