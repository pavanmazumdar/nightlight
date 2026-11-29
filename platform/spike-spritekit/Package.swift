// swift-tools-version:5.9
// THROWAWAY spike (story #16). UNTESTED: no Swift toolchain when written.
import PackageDescription

let package = Package(
    name: "NightlightSpike",
    platforms: [.macOS(.v13), .iOS(.v16)],
    products: [
        .library(name: "NLCore", targets: ["NLCore"]),
    ],
    targets: [
        // C++ core (symlinked) plus a C shim Swift can import without C++ interop.
        .target(name: "NLCore", path: "Sources/NLCore", publicHeadersPath: "include"),
        .executableTarget(name: "NightlightSpike", dependencies: ["NLCore"], path: "Sources/NightlightSpike"),
    ],
    cxxLanguageStandard: .cxx20
)
