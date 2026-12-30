#include <lamflow/plugin.hpp>

#include "text_stream_source.hpp"
#include "tts_synthesize.hpp"
#include "wav_audio_sink.hpp"

using lamflow_tts::TextStreamSourceKernel;
using lamflow_tts::TtsSynthesizeKernel;
using lamflow_tts::WavAudioSinkKernel;

LAMFLOW_REGISTER_KERNEL_AS(TtsSynthesizeKernel, "TtsSynthesize");
LAMFLOW_REGISTER_KERNEL_AS(TextStreamSourceKernel, "TextStreamSource");
LAMFLOW_REGISTER_KERNEL_AS(WavAudioSinkKernel, "WavAudioSink");

#ifdef LAMFLOW_DEFINE_KERNEL_PLUGIN_COMPAT_EX
LAMFLOW_DEFINE_KERNEL_PLUGIN_COMPAT_EX(
    "0.12.0",
    LAMFLOW_HOST_FEATURE_KERNEL_HOOKS |
        LAMFLOW_HOST_FEATURE_STREAMING_CONTINUE |
        LAMFLOW_HOST_FEATURE_LIVE_OPTIONS,
    "kernel_hooks,streaming_continue,live_options")
#else
LAMFLOW_DEFINE_KERNEL_PLUGIN()
#endif
