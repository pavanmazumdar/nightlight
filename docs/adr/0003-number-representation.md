# ADR-0003: Number representation (fixed-point vs float)
Status: proposed
Date: 2026-11-29

## Context
The core must give identical results on iOS, desktop and the handheld (determinism, ADR-0001). Working assumption for the handheld: RP2350 (PRD open question 6).

| | Fixed-point (Q16.16, `int32_t`) | Float (`float`) |
|---|---|---|
| Determinism | Bit-exact on every CPU and compiler; integer ops only | Same source can differ across compilers and flags (FMA contraction, fast-math, x87/NEON paths) unless tightly constrained |
| RP2350 (Cortex-M33, single-precision FPU) | Fast: integer add and shift; multiply needs a 64-bit intermediate (`SMULL`, cheap) | Fast: hardware single-precision |
| RP2040 (Cortex-M0+, no FPU) | Fast | Software emulation, roughly 10-50x slower per op |
| ESP32 | Fast on all variants | Fast with FPU (ESP32, S3), emulated without (C3) |
| Precision | Uniform: 1/65536 px everywhere | Shrinks away from zero; 24-bit mantissa |
| Code clarity | Needs a wrapper type, explicit conversions | Plain arithmetic |
| Replay and tests | Exact equality on state | Equality works only while every platform matches exactly |

Level geometry is small (rooms of 16x16 tiles of 16 px, so 256 px), so range is not a constraint.

## Decision
Proposed: fixed-point, Q16.16 in `int32_t`.
- Range: -32768 to +32767.99998 pixels. Precision: 1/65536 px.
- Multiply and divide use an `int64_t` intermediate. No floating point in `core/`.
- A small `Fixed` value type (constexpr, no heap) holds the operations. Shells convert to float only when drawing.

The RP2350's FPU makes float viable there, but determinism across all three targets is the deciding factor, and fixed-point keeps the RP2040 and C3-class ESP32 options open.

The author accepts or rejects this ADR. If accepted, a separate story implements `Fixed`.

## Consequences
- Bit-identical replays across iOS, desktop and handheld, and exact-equality tests.
- Tilemap collision (#10) and movement (#11) use `Fixed`.
- A little more code than plain floats: a wrapper type and conversion helpers.
- Board choice no longer affects the core; revisiting it does not reopen this ADR.
