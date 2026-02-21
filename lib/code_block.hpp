#pragma once

#include <string>
#include "markdown_item.hpp"

namespace cppm {

/**
 * @brief 围栏代码块元素（扩展语法）
 *
 * 支持语言标识，代码内容为纯文本不解析行内元素。
 */
class CodeBlock : public MarkdownItem {
public:
  std::string toMarkdown() const override {
    std::string result = "```" + language_ + "\n" + code_ + "\n```";
    return result;
  }

  std::string toHtml() const override {
    std::string cls;
    if (!language_.empty()) {
      cls = " class=\"language-" + language_ + "\"";
    }
    return "<pre><code" + cls + ">" + escapeHtml(code_) + "</code></pre>";
  }

  /** @brief 语言标识（可为空） */
  std::string language_;
  /** @brief 代码内容（纯文本） */
  std::string code_;

private:
  static std::string escapeHtml(const std::string& s) {
    std::string result;
    result.reserve(s.size());
    for (char c : s) {
      switch (c) {
        case '<': result += "&lt;"; break;
        case '>': result += "&gt;"; break;
        case '&': result += "&amp;"; break;
        case '"': result += "&quot;"; break;
        default: result += c; break;
      }
    }
    return result;
  }
};

} // namespace cppm
