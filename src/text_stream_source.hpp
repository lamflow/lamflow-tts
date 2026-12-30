#pragma once

#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>

#include <lamflow/flow.hpp>

namespace lamflow_tts {

class TextStreamSourceKernel final : public lamflow::Kernel {
 public:
  static void GetContract(lamflow::Contract& c) {
    c.OutputSetBuiltin(0, LAMFLOW_TYPE_STR);
  }

  lamflow::Status Initialize(lamflow::Context& cc) override {
    text_ = cc.OptionStr("text", "Hello from LamFlow streaming text to speech.");
    words_per_token_ =
        std::max<int64_t>(0, cc.OptionI64("words_per_token", 2));
    token_interval_ms_ =
        std::max<int64_t>(0, cc.OptionI64("token_interval_ms", 0));
    start_ts_us_ = cc.OptionI64("start_ts_us", 0);
    ts_step_us_ = std::max<int64_t>(1, cc.OptionI64("ts_step_us", 20000));
    repeat_ = std::max<int64_t>(1, cc.OptionI64("repeat", 1));
    BuildTokens();
    return lamflow::Status::Ok();
  }

  lamflow::Status BeginRun(lamflow::Context&) override {
    index_ = 0;
    return lamflow::Status::Ok();
  }

  lamflow::Status Process(lamflow::Context& cc) override {
    if (index_ >= tokens_.size()) {
      cc.SourceDone();
      return lamflow::Status::Ok();
    }
    const bool is_final = (index_ + 1 == tokens_.size());
    const int64_t ts =
        start_ts_us_ + static_cast<int64_t>(index_) * ts_step_us_;
    lamflow::Packet pkt = lamflow::Packet::FromStr(tokens_[index_].c_str()).At(ts);
    pkt.SetMetadata("llm.token_index", static_cast<int64_t>(index_));
    pkt.SetMetadata("llm.is_final", is_final);
    cc.Emit(0, std::move(pkt));
    cc.CounterAdd("TextStreamSource.tokens_emitted", 1);
    ++index_;

    if (index_ >= tokens_.size()) {
      cc.SourceDone();
    } else if (token_interval_ms_ > 0) {
      cc.SourceYield(static_cast<uint64_t>(token_interval_ms_));
    }
    return lamflow::Status::Ok();
  }

 private:
  void BuildTokens() {
    tokens_.clear();
    for (int64_t r = 0; r < repeat_; ++r) {
      if (words_per_token_ <= 0) {
        if (!text_.empty()) tokens_.push_back(text_);
        continue;
      }
      std::vector<std::string> words;
      size_t i = 0;
      while (i < text_.size()) {
        size_t j = i;
        while (j < text_.size() && text_[j] != ' ') ++j;
        while (j < text_.size() && text_[j] == ' ') ++j;
        words.push_back(text_.substr(i, j - i));
        i = j;
      }
      if (words.empty() && !text_.empty()) {
        words.push_back(text_);
      }
      for (size_t w = 0; w < words.size();
           w += static_cast<size_t>(words_per_token_)) {
        std::string chunk;
        for (size_t k = 0;
             k < static_cast<size_t>(words_per_token_) && w + k < words.size();
             ++k) {
          chunk += words[w + k];
        }
        tokens_.push_back(std::move(chunk));
      }
    }
  }

  std::string text_;
  int64_t words_per_token_ = 2;
  int64_t token_interval_ms_ = 0;
  int64_t start_ts_us_ = 0;
  int64_t ts_step_us_ = 20000;
  int64_t repeat_ = 1;
  std::vector<std::string> tokens_;
  size_t index_ = 0;
};

}  // namespace lamflow_tts
