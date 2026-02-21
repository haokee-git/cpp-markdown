#pragma once

#include <memory>
#include <string>
#include <vector>
#include "markdown_item.hpp"

namespace cppm {

/**
 * @brief 粗斜体元素
 *
 * 使用 `***` 包裹的行内元素，渲染为 HTML `<strong><em>` 标签。
 */
class BoldItalic : public MarkdownItem {
public:
  std::string toMarkdown() const override {
    std::string result = "***";
    for (auto& child : children_) {
      result += child->toMarkdown();
    }
    result += "***";
    return result;
  }

  std::string toHtml() const override {
    std::string result = "<strong><em>";
    for (auto& child : children_) {
      result += child->toHtml();
    }
    result += "</em></strong>";
    return result;
  }

  /** @brief 行内元素列表 */
  std::vector<std::shared_ptr<MarkdownItem>> children_;
};

} // namespace cppm
