#pragma once

#include <string>
#include "markdown_item.hpp"

namespace cppm {

/**
 * @brief 纯文本元素，不包含任何格式化
 *
 * 在 HTML 输出时会对特殊字符进行转义。
 */
class Text : public MarkdownItem {
public:
  /**
   * @brief 构造纯文本元素
   * @param content 文本内容
   */
  explicit Text(const std::string& content) : content_(content) {}

  std::string toMarkdown() const override {
    return content_;
  }

  std::string toHtml() const override {
    return escapeHtml(content_);
  }

  /** @brief 文本内容 */
  std::string content_;

private:
  /**
   * @brief 对字符串进行 HTML 转义
   * @param s 原始字符串
   * @return 转义后的字符串
   */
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
