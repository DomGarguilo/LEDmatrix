// Hardware-free logic, kept separate so it can be compiled and tested on a PC.
// Tests live in test/test_logic.cpp. Do not include Arduino headers here.
#pragma once
#include <stddef.h>

#define MIN_FRAME_DURATION_MS 16  // ~60 FPS cap

// Maps a matrix position to the pixel index in the frame buffer,
// accounting for the serpentine layout of the LED strips (odd rows run backwards).
inline int serpentineIndex(int row, int col, int length) {
  return row * length + (row % 2 == 0 ? col : length - 1 - col);
}

// Number of LEDs to light for a progress bar.
inline int progressLedCount(size_t processed, size_t total, int numLeds) {
  return total == 0 ? 0 : (int)(processed * numLeds / total);
}

// Playback position within the current animation.
struct Playback {
  int frameIndex = 0;
  int repeatCount = 0;
  bool loaded = false;
  unsigned long previousMillis = 0;  // last time a frame was shown
};

const int STEP_WAIT = -1;     // nothing to do yet
const int STEP_DONE = -2;     // animation finished, move to the next one
const int STEP_INVALID = -3;  // animation has no frames or no repeats, skip it

// Advances playback. Returns the index of the frame to show now, or one of the STEP_ codes.
inline int stepPlayback(Playback& p, unsigned long now, int frameCount, int repeats, int frameDuration) {
  if (repeats <= 0 || frameCount <= 0) return STEP_INVALID;
  if (frameDuration < MIN_FRAME_DURATION_MS) frameDuration = MIN_FRAME_DURATION_MS;

  if (!p.loaded) {
    p.loaded = true;
    p.repeatCount = 0;
    p.previousMillis = now - frameDuration;  // show the first frame immediately
  }

  if (now - p.previousMillis < (unsigned long)frameDuration) return STEP_WAIT;

  if (p.frameIndex < frameCount) {
    p.previousMillis = now;
    return p.frameIndex++;
  }

  // all frames shown and the last one has had its full duration
  if (p.repeatCount < repeats - 1) {
    p.repeatCount++;
    p.frameIndex = 0;
    p.previousMillis = now - frameDuration;  // restart immediately
    return STEP_WAIT;
  }

  p = Playback();
  return STEP_DONE;
}
