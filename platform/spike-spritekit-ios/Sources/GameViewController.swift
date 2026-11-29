// THROWAWAY spike (story #16): iOS view controller hosting the shared GameScene.
import UIKit
import SpriteKit

final class GameViewController: UIViewController {
    private var scenePresented = false

    override func loadView() {
        view = SKView()
    }

    override func viewDidAppear(_ animated: Bool) {
        super.viewDidAppear(animated)
        guard !scenePresented else { return }
        scenePresented = true
        let skView = view as! SKView
        skView.showsFPS = true
        skView.showsNodeCount = true
        let scene = GameScene(size: CGSize(width: 384, height: 384))
        scene.scaleMode = .aspectFit
        skView.presentScene(scene)
        skView.ignoresSiblingOrder = true
    }
}
