#pragma once

#include <string>
#include "markdown_item.hpp"

namespace cppm {

/**
 * @brief 图片元素
 *
 * 支持替代文本、图片地址和可选的图片标题。
 */
class Image : public MarkdownItem {
public:
  std::string toMarkdown() const override {
    std::string result = "![" + alt_ + "](" + url_;
    if (!title_.empty()) {
      result += " \"" + title_ + "\"";
    }
    result += ")";
    return result;
  }

  std::string toHtml() const override {
    std::string result = "<img src=\"" + url_ + "\" alt=\"" + alt_ + "\"";
    if (!title_.empty()) {
      result += " title=\"" + title_ + "\"";
    }
    result += " />";
    return result;
  }

  /** @brief 替代文本 */
  std::string alt_;
  /** @brief 图片地址 */
  std::string url_;
  /** @brief 可选的图片标题 */
  std::string title_;
};

} // namespace cppm
