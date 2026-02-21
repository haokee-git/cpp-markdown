#pragma once

#include <memory>
#include <string>
#include <vector>
#include "markdown_item.hpp"

namespace cppm {

/**
 * @brief 上标元素（扩展语法）
 *
 * 使用 `^` 包裹的行内元素，渲染为 HTML `<sup>` 标签。
 */
class Superscript : public MarkdownItem {
public:
  std::string toMarkdown() const override {
    std::string result = "^";
    for (auto& child : children_) {
      result += child->toMarkdown();
    }
    result += "^";
    return result;
  }

  std::string toHtml() const override {
    std::string result = "<sup>";
    for (auto& child : children_) {
      result += child->toHtml();
    }
    result += "</sup>";
    return result;
  }

  /** @brief 行内元素列表 */
  std::vector<std::shared_ptr<MarkdownItem>> children_;
};

} // namespace cppm
