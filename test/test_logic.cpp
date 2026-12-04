// Host tests for main/logic.h. Run from the repo root:
//   g++ -std=c++17 -Wall -Wextra -Imain test/test_logic.cpp -o build/test_logic && build/test_logic
#undef NDEBUG
#include <cassert>
#include <cstdio>
#include "logic.h"

static void testSerpentine() {
  assert(serpentineIndex(0, 0, 16) == 0);
  assert(serpentineIndex(0, 15, 16) == 15);
  assert(serpentineIndex(1, 0, 16) == 31);  // odd rows are reversed
  assert(serpentineIndex(1, 15, 16) == 16);
  assert(serpentineIndex(2, 3, 16) == 35);
  assert(serpentineIndex(15, 0, 16) == 255);

  // every pixel is used exactly once
  bool seen[256] = {};
  for (int r = 0; r < 16; r++)
    for (int c = 0; c < 16; c++) {
      int i = serpentineIndex(r, c, 16);
      assert(i >= 0 && i < 256 && !seen[i]);
      seen[i] = true;
    }
}

static void testProgress() {
  assert(progressLedCount(0, 10, 256) == 0);
  assert(progressLedCount(5, 10, 256) == 128);
  assert(progressLedCount(10, 10, 256) == 256);
  assert(progressLedCount(3, 0, 256) == 0);  // no division by zero
}

static void testPlaybackRepeats() {
  Playback p;
  // 2 frames, 2 repeats, 100ms per frame
  assert(stepPlayback(p, 0, 2, 2, 100) == 0);  // first frame is immediate
  assert(stepPlayback(p, 50, 2, 2, 100) == STEP_WAIT);
  assert(stepPlayback(p, 100, 2, 2, 100) == 1);
  assert(stepPlayback(p, 150, 2, 2, 100) == STEP_WAIT);
  assert(stepPlayback(p, 200, 2, 2, 100) == STEP_WAIT);  // rewinds for the second pass
  assert(stepPlayback(p, 200, 2, 2, 100) == 0);          // and restarts without delay
  assert(stepPlayback(p, 300, 2, 2, 100) == 1);
  assert(stepPlayback(p, 399, 2, 2, 100) == STEP_WAIT);  // last frame gets its full duration
  assert(stepPlayback(p, 400, 2, 2, 100) == STEP_DONE);
  assert(!p.loaded && p.frameIndex == 0 && p.repeatCount == 0);
}

static void testSingleFrameHoldsForDuration() {
  Playback p;
  assert(stepPlayback(p, 1000, 1, 1, 500) == 0);
  assert(stepPlayback(p, 1499, 1, 1, 500) == STEP_WAIT);
  assert(stepPlayback(p, 1500, 1, 1, 500) == STEP_DONE);
}

static void testMinimumFrameDuration() {
  Playback p;
  assert(stepPlayback(p, 0, 2, 1, 0) == 0);
  assert(stepPlayback(p, 15, 2, 1, 0) == STEP_WAIT);
  assert(stepPlayback(p, 16, 2, 1, 0) == 1);
}

static void testInvalidAnimations() {
  Playback p;
  assert(stepPlayback(p, 0, 0, 1, 100) == STEP_INVALID);
  assert(stepPlayback(p, 0, 3, 0, 100) == STEP_INVALID);
  assert(stepPlayback(p, 0, 3, -1, 100) == STEP_INVALID);
  assert(!p.loaded);
}

static void testMillisRollover() {
  Playback p;
  unsigned long nearMax = (unsigned long)-1 - 10;
  assert(stepPlayback(p, nearMax, 2, 1, 100) == 0);
  assert(stepPlayback(p, nearMax + 50, 2, 1, 100) == STEP_WAIT);  // wrapped past zero
  assert(stepPlayback(p, nearMax + 100, 2, 1, 100) == 1);
}

int main() {
  testSerpentine();
  testProgress();
  testPlaybackRepeats();
  testSingleFrameHoldsForDuration();
  testMinimumFrameDuration();
  testInvalidAnimations();
  testMillisRollover();
  puts("all logic tests passed");
}
