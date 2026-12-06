# platform/

Thin shells around `core/` (ADR-0002). Shared, tested headers: `art_lookup.hpp`, `animation.hpp`, `clock.hpp`, `touch.hpp`.

## ios/
Swift/SpriteKit app. `App/` is the shell, `Core/` the C bridge to the core. It loads level 1 (`core/levels/level_1.hpp`); after finishing it, relaunch the app to play again.

Open `ios/Nightlight.xcodeproj`, pick an iPhone simulator and Run. Or:

    cd platform/ios
    xcodebuild -scheme Nightlight -destination 'platform=iOS Simulator,name=iPhone 18 Pro' -derivedDataPath build build
    xcrun simctl install booted build/Build/Products/Debug-iphonesimulator/Nightlight.app
    xcrun simctl launch booted com.pavanmazumdar.nightlight

The project is generated from `ios/project.yml`: after adding or removing a source file (including in `core/`), run `xcodegen generate` in `ios/` and commit the result. No signing team is stored; a device build needs yours, set locally.

| Action | Touch | Keyboard | Controller |
|---|---|---|---|
| Move | arrows under the thumb, left half: a tap steps about 0.45 tile, a hold keeps moving up to full speed | arrow keys | d-pad, left stick |
| Jump (A) | swipe up on the right half; quick flick up (30 pt in 0.1 s) on the left; a swipe or flick more than 30° off vertical also steers until landing | Z | bottom button |
| Attack (B) | tap, right half | X | right button |
| X, Y | | A, S | left, top buttons |

T switches between normal and calm animation speeds. The app name players see is `APP_DISPLAY_NAME` in `project.yml`. The icon is made by `tools/gen_app_icon.py`.

## spike-*
Throwaway spikes from story #16; deleted after #41 closes.
