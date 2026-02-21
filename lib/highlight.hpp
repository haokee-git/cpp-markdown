#pragma once

#include <memory>
#include <string>
#include <vector>
#include "markdown_item.hpp"

namespace cppm {

/**
 * @brief 高亮元素（扩展语法）
 *
 * 使用 `==` 包裹的行内元素，渲染为 HTML `<mark>` 标签。
 */
class Highlight : public MarkdownItem {
public:
  std::string toMarkdown() const override {
    std::string result = "==";
    for (auto& child : children_) {
      result += child->toMarkdown();
    }
    result += "==";
    return result;
  }

  std::string toHtml() const override {
    std::string result = "<mark>";
    for (auto& child : children_) {
      result += child->toHtml();
    }
    result += "</mark>";
    return result;
  }

  /** @brief 行内元素列表 */
  std::vector<std::shared_ptr<MarkdownItem>> children_;
};

} // namespace cppm
