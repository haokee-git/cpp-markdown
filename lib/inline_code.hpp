#pragma once

#include <string>
#include "markdown_item.hpp"

namespace cppm {

/**
 * @brief 行内代码元素
 *
 * 使用反引号包裹的代码片段，渲染为 HTML `<code>` 标签。
 * 代码内容为纯文本，不解析行内元素。
 */
class InlineCode : public MarkdownItem {
public:
  /**
   * @brief 构造行内代码元素
   * @param code 代码内容
   */
  explicit InlineCode(const std::string& code) : code_(code) {}

  std::string toMarkdown() const override {
    return "`" + code_ + "`";
  }

  std::string toHtml() const override {
    return "<code>" + escapeHtml(code_) + "</code>";
  }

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
