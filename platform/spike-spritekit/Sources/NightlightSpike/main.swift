// THROWAWAY spike (story #16). UNTESTED. macOS entry point; iOS needs an Xcode project reusing GameScene.swift.
import AppKit
import SpriteKit

final class AppDelegate: NSObject, NSApplicationDelegate {
    var window: NSWindow!
    func applicationDidFinishLaunching(_ n: Notification) {
        let view = SKView(frame: NSRect(x: 0, y: 0, width: 384, height: 384))
        window = NSWindow(contentRect: view.frame, styleMask: [.titled, .closable], backing: .buffered, defer: false)
        window.title = "nightlight spike"
        window.contentView = view
        window.makeKeyAndOrderFront(nil)
        view.presentScene(GameScene())
        NSApp.activate(ignoringOtherApps: true)
    }
    func applicationShouldTerminateAfterLastWindowClosed(_ a: NSApplication) -> Bool { true }
}

let app = NSApplication.shared
let delegate = AppDelegate()
app.delegate = delegate
app.setActivationPolicy(.regular)
app.run()
