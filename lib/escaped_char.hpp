#pragma once

#include <string>
#include "markdown_item.hpp"

namespace cppm {

/**
 * @brief 转义字符元素
 *
 * 使用 `\` 转义的特殊字符，HTML 输出时进行 HTML 转义。
 */
class EscapedChar : public MarkdownItem {
public:
  /**
   * @brief 构造转义字符元素
   * @param ch 被转义的字符
   */
  explicit EscapedChar(char ch) : char_(ch) {}

  std::string toMarkdown() const override {
    return std::string("\\") + char_;
  }

  std::string toHtml() const override {
    switch (char_) {
      case '<': return "&lt;";
      case '>': return "&gt;";
      case '&': return "&amp;";
      case '"': return "&quot;";
      default: return std::string(1, char_);
    }
  }

  /** @brief 被转义的字符 */
  char char_;
};

} // namespace cppm
