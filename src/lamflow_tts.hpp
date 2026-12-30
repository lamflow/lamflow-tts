#pragma once

namespace lamflow_tts {

// Registers TtsSynthesize, TextStreamSource, and WavAudioSink into the
// statically linked LamFlow Core registry (for Android/iOS/embedded C++ hosts).
// Returns 0 on success.
int RegisterStaticKernels();

}  // namespace lamflow_tts
