#pragma once

#include <memory>
#include <string>
#include <vector>
#include "markdown_item.hpp"

namespace cppm {

/**
 * @brief 超链接元素
 *
 * 支持链接文本（可包含行内元素）、链接地址和可选的链接标题。
 */
class Link : public MarkdownItem {
public:
  std::string toMarkdown() const override {
    std::string result = "[";
    for (auto& child : children_) {
      result += child->toMarkdown();
    }
    result += "](" + url_;
    if (!title_.empty()) {
      result += " \"" + title_ + "\"";
    }
    result += ")";
    return result;
  }

  std::string toHtml() const override {
    std::string result = "<a href=\"" + url_ + "\"";
    if (!title_.empty()) {
      result += " title=\"" + title_ + "\"";
    }
    result += ">";
    for (auto& child : children_) {
      result += child->toHtml();
    }
    result += "</a>";
    return result;
  }

  /** @brief 链接文本（行内元素列表） */
  std::vector<std::shared_ptr<MarkdownItem>> children_;
  /** @brief 链接地址 */
  std::string url_;
  /** @brief 可选的链接标题 */
  std::string title_;
};

} // namespace cppm
