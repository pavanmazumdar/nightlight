import SpriteKit

/// Textures from the bundled art folder; `original/` wins over `ai/` (art_lookup.hpp).
enum Art {
    private static let root = Bundle.main.resourcePath! + "/art"

    static func texture(_ name: String) -> SKTexture? {
        var path = [CChar](repeating: 0, count: 1024)
        guard nl_resolve_art(root, name + ".png", &path, Int32(path.count)),
              let image = UIImage(contentsOfFile: String(cString: path)) else { return nil }
        let texture = SKTexture(image: image)
        texture.filteringMode = .nearest
        return texture
    }

    static func required(_ name: String) -> SKTexture {
        guard let texture = texture(name) else { fatalError("missing art: \(name)") }
        return texture
    }

    /// `name_01`, `name_02`... for as many as exist; at least the first.
    static func frames(_ name: String) -> [SKTexture] {
        var frames = [required(name + "_01")]
        while let next = texture(String(format: "%@_%02d", name, frames.count + 1)) { frames.append(next) }
        return frames
    }
}
