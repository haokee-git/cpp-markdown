#pragma once

#include <memory>
#include <string>
#include <vector>
#include "markdown_item.hpp"

namespace cppm {

/**
 * @brief 下标元素（扩展语法）
 *
 * 使用 `~` 包裹的行内元素，渲染为 HTML `<sub>` 标签。
 */
class Subscript : public MarkdownItem {
public:
  std::string toMarkdown() const override {
    std::string result = "~";
    for (auto& child : children_) {
      result += child->toMarkdown();
    }
    result += "~";
    return result;
  }

  std::string toHtml() const override {
    std::string result = "<sub>";
    for (auto& child : children_) {
      result += child->toHtml();
    }
    result += "</sub>";
    return result;
  }

  /** @brief 行内元素列表 */
  std::vector<std::shared_ptr<MarkdownItem>> children_;
};

} // namespace cppm
