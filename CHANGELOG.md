# Changelog

All notable changes to this library are documented in this file.

## 2.2.0 - Unreleased

- Added support for 8x8-Pad protocol `0x03`; `0x02` devices keep working.
- Added `readKeyBitmap()` and `bitmapIsPressed()` for reading all keys in one short transaction (protocol `0x03`).
- Added `isProtocolSupported()`, `readLastError()` and `readErrorCount()`.
- `PAD_GRID_PROTOCOL_VERSION` is now `0x03`. Sketches that compare it with `readProtocolVersion()` should call `isProtocolSupported()` instead.
- Added the `PadGrid8x8.h` compatibility header that the README already described.
- Fixed a short I2C response leaking into the next read.
- Fixed brightness jumps in the BrightnessWave example.
- KeyToLED and ToggleKeys now send one packed frame instead of 128 single writes.
- Examples no longer wait forever for a serial monitor.
- Corrected the default I2C pins for Mega 2560 and ESP32-C6 in the documentation.

## 2.1.0 - 2026-04-09

- Renamed the published Arduino library package to `FREEPOET_keypad`.
- Renamed the primary header to `FREEPOET_keypad.h` and the primary class to `FREEPOET_keypad`.
- Kept a compatibility type alias for sketches that still reference `PadGrid8x8` after including the new header.
- Updated examples, metadata, and release documents to use the new package name.

## 2.0.0 - 2026-04-09

- Updated the library to match 8x8-Pad IIC protocol `0x02`.
- Added preferred LED APIs for `level`, `level block`, packed block, 8x8 block, and full-frame writes.
- Kept legacy RGB methods as compatibility helpers that quantize to grayscale level.
- Added automatic fallback for large frame writes on Arduino cores with small `Wire` buffers.
- Updated examples, keywords, and README for level-based buffered LED semantics.
- Confirmed there is no external third-party Arduino library dependency.

## 1.0.0

- Initial Arduino library release with key read support and legacy RGB-oriented LED APIs.
