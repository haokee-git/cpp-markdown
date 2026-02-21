#pragma once

#include <memory>
#include <string>
#include <vector>
#include "markdown_item.hpp"

namespace cppm {

/**
 * @brief 引用块元素
 *
 * 可嵌套，内部可包含任意块级元素。
 * Markdown 输出时每行前加 `> ` 前缀。
 */
class Blockquote : public MarkdownItem {
public:
  std::string toMarkdown() const override {
    std::string inner;
    for (size_t i = 0; i < children_.size(); ++i) {
      inner += children_[i]->toMarkdown();
      if (i + 1 < children_.size()) {
        inner += "\n";
      }
    }
    std::string result;
    size_t pos = 0;
    while (pos < inner.size()) {
      size_t end = inner.find('\n', pos);
      if (end == std::string::npos) {
        result += "> " + inner.substr(pos);
        break;
      }
      result += "> " + inner.substr(pos, end - pos) + "\n";
      pos = end + 1;
    }
    if (inner.empty()) {
      result = ">";
    }
    return result;
  }

  std::string toHtml() const override {
    std::string result = "<blockquote>";
    for (auto& child : children_) {
      result += child->toHtml();
    }
    result += "</blockquote>";
    return result;
  }

  /** @brief 块级元素列表（支持嵌套引用、段落、列表等） */
  std::vector<std::shared_ptr<MarkdownItem>> children_;
};

} // namespace cppm
