#pragma once

#include <map>
#include <string>
#include "markdown_item.hpp"

namespace cppm {

/**
 * @brief Emoji 表情元素（扩展语法）
 *
 * 支持 shortcode 形式，渲染时转换为对应的 Unicode Emoji 字符。
 */
class Emoji : public MarkdownItem {
public:
  /**
   * @brief 构造 Emoji 元素
   * @param shortcode Emoji 短代码（如 joy、heart）
   */
  explicit Emoji(const std::string& shortcode) : shortcode_(shortcode) {}

  std::string toMarkdown() const override {
    return ":" + shortcode_ + ":";
  }

  std::string toHtml() const override {
    static const std::map<std::string, std::string> emojiMap = {
      {"smile", "\xF0\x9F\x98\x84"},
      {"laughing", "\xF0\x9F\x98\x86"},
      {"joy", "\xF0\x9F\x98\x82"},
      {"heart", "\xE2\x9D\xA4\xEF\xB8\x8F"},
      {"thumbsup", "\xF0\x9F\x91\x8D"},
      {"+1", "\xF0\x9F\x91\x8D"},
      {"thumbsdown", "\xF0\x9F\x91\x8E"},
      {"-1", "\xF0\x9F\x91\x8E"},
      {"fire", "\xF0\x9F\x94\xA5"},
      {"star", "\xE2\xAD\x90"},
      {"check", "\xE2\x9C\x85"},
      {"x", "\xE2\x9D\x8C"},
      {"warning", "\xE2\x9A\xA0\xEF\xB8\x8F"},
      {"rocket", "\xF0\x9F\x9A\x80"},
      {"eyes", "\xF0\x9F\x91\x80"},
      {"tada", "\xF0\x9F\x8E\x89"},
      {"thinking", "\xF0\x9F\xA4\x94"},
      {"clap", "\xF0\x9F\x91\x8F"},
      {"wave", "\xF0\x9F\x91\x8B"},
      {"pray", "\xF0\x9F\x99\x8F"},
      {"100", "\xF0\x9F\x92\xAF"},
      {"bug", "\xF0\x9F\x90\x9B"},
      {"sparkles", "\xE2\x9C\xA8"},
      {"zap", "\xE2\x9A\xA1"},
      {"bulb", "\xF0\x9F\x92\xA1"},
      {"memo", "\xF0\x9F\x93\x9D"},
      {"gift", "\xF0\x9F\x8E\x81"},
      {"crown", "\xF0\x9F\x91\x91"},
      {"gem", "\xF0\x9F\x92\x8E"},
      {"sun", "\xE2\x98\x80\xEF\xB8\x8F"},
      {"moon", "\xF0\x9F\x8C\x99"},
      {"cloud", "\xE2\x98\x81\xEF\xB8\x8F"},
      {"umbrella", "\xE2\x98\x82\xEF\xB8\x8F"},
      {"coffee", "\xE2\x98\x95"},
      {"pizza", "\xF0\x9F\x8D\x95"},
      {"beer", "\xF0\x9F\x8D\xBA"},
      {"muscle", "\xF0\x9F\x92\xAA"},
      {"ok_hand", "\xF0\x9F\x91\x8C"},
      {"v", "\xE2\x9C\x8C\xEF\xB8\x8F"},
      {"point_up", "\xE2\x98\x9D\xEF\xB8\x8F"},
      {"raised_hands", "\xF0\x9F\x99\x8C"},
      {"sob", "\xF0\x9F\x98\xAD"},
      {"angry", "\xF0\x9F\x98\xA0"},
      {"sweat_smile", "\xF0\x9F\x98\x85"},
      {"sunglasses", "\xF0\x9F\x98\x8E"},
      {"heart_eyes", "\xF0\x9F\x98\x8D"},
      {"wink", "\xF0\x9F\x98\x89"},
      {"blush", "\xF0\x9F\x98\x8A"},
      {"grin", "\xF0\x9F\x98\x81"},
      {"poop", "\xF0\x9F\x92\xA9"},
      {"ghost", "\xF0\x9F\x91\xBB"},
      {"skull", "\xF0\x9F\x92\x80"},
      {"alien", "\xF0\x9F\x91\xBD"},
      {"robot", "\xF0\x9F\xA4\x96"},
      {"cat", "\xF0\x9F\x90\xB1"},
      {"dog", "\xF0\x9F\x90\xB6"},
      {"snake", "\xF0\x9F\x90\x8D"},
      {"dragon", "\xF0\x9F\x90\x89"},
      {"unicorn", "\xF0\x9F\xA6\x84"},
    };
    auto it = emojiMap.find(shortcode_);
    if (it != emojiMap.end()) {
      return it->second;
    }
    return ":" + shortcode_ + ":";
  }

  /** @brief Emoji 短代码（如 joy、heart） */
  std::string shortcode_;
};

} // namespace cppm
