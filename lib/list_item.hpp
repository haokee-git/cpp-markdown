#pragma once

#include <memory>
#include <string>
#include <vector>
#include "markdown_item.hpp"

namespace cppm {

/**
 * @brief 列表项元素
 *
 * 内部可包含块级元素，支持嵌套列表。
 */
class ListItem : public MarkdownItem {
public:
  std::string toMarkdown() const override {
    std::string result;
    for (size_t i = 0; i < children_.size(); ++i) {
      result += children_[i]->toMarkdown();
      if (i + 1 < children_.size()) {
        result += "\n";
      }
    }
    return result;
  }

  std::string toHtml() const override {
    std::string result = "<li>";
    for (auto& child : children_) {
      result += child->toHtml();
    }
    result += "</li>";
    return result;
  }

  /** @brief 块级元素列表 */
  std::vector<std::shared_ptr<MarkdownItem>> children_;
};

} // namespace cppm
