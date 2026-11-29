// THROWAWAY spike (story #16): iOS view controller hosting the shared GameScene.
import UIKit
import SpriteKit

final class GameViewController: UIViewController {
    override func loadView() {
        view = SKView()
    }

    override func viewDidLoad() {
        super.viewDidLoad()
        let skView = view as! SKView
        let scene = GameScene()
        scene.scaleMode = .aspectFit
        skView.presentScene(scene)
        skView.ignoresSiblingOrder = true
    }
}
