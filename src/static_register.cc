#include "lamflow_tts.hpp"
#include "text_stream_source.hpp"
#include "tts_synthesize.hpp"
#include "wav_audio_sink.hpp"

namespace lamflow_tts {

int RegisterStaticKernels() {
  if (lamflow::RegisterKernel<TtsSynthesizeKernel>("TtsSynthesize") != 0) {
    return -1;
  }
  if (lamflow::RegisterKernel<TextStreamSourceKernel>("TextStreamSource") != 0) {
    return -1;
  }
  if (lamflow::RegisterKernel<WavAudioSinkKernel>("WavAudioSink") != 0) {
    return -1;
  }
  return 0;
}

}  // namespace lamflow_tts
