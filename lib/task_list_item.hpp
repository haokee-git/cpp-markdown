#pragma once

#include <memory>
#include <string>
#include <vector>
#include "markdown_item.hpp"

namespace cppm {

/**
 * @brief 任务列表项元素
 *
 * 包含勾选状态和行内元素内容。
 */
class TaskListItem : public MarkdownItem {
public:
  TaskListItem() : checked_(false) {}

  std::string toMarkdown() const override {
    std::string result = checked_ ? "[x] " : "[ ] ";
    for (auto& child : children_) {
      result += child->toMarkdown();
    }
    return result;
  }

  std::string toHtml() const override {
    std::string result = "<li><input type=\"checkbox\"";
    if (checked_) {
      result += " checked";
    }
    result += " disabled /> ";
    for (auto& child : children_) {
      result += child->toHtml();
    }
    result += "</li>";
    return result;
  }

  /** @brief 是否已勾选 */
  bool checked_;
  /** @brief 行内元素列表 */
  std::vector<std::shared_ptr<MarkdownItem>> children_;
};

} // namespace cppm
