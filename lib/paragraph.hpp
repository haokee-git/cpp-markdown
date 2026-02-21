#pragma once

#include <memory>
#include <string>
#include <vector>
#include "markdown_item.hpp"

namespace cppm {

/**
 * @brief 段落元素
 *
 * 内部包含多个行内元素，段落间以空行分隔。
 */
class Paragraph : public MarkdownItem {
public:
  std::string toMarkdown() const override {
    std::string result;
    for (auto& child : children_) {
      result += child->toMarkdown();
    }
    return result;
  }

  std::string toHtml() const override {
    std::string result = "<p>";
    for (auto& child : children_) {
      result += child->toHtml();
    }
    result += "</p>";
    return result;
  }

  /** @brief 行内元素列表 */
  std::vector<std::shared_ptr<MarkdownItem>> children_;
};

} // namespace cppm
