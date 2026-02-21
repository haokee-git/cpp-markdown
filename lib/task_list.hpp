#pragma once

#include <memory>
#include <string>
#include <vector>
#include "markdown_item.hpp"
#include "task_list_item.hpp"

namespace cppm {

/**
 * @brief 任务列表元素（扩展语法）
 *
 * 包含多个任务列表项，支持勾选和未勾选状态。
 */
class TaskList : public MarkdownItem {
public:
  std::string toMarkdown() const override {
    std::string result;
    for (size_t i = 0; i < items_.size(); ++i) {
      result += "- " + items_[i]->toMarkdown();
      if (i + 1 < items_.size()) {
        result += "\n";
      }
    }
    return result;
  }

  std::string toHtml() const override {
    std::string result = "<ul>";
    for (auto& item : items_) {
      result += item->toHtml();
    }
    result += "</ul>";
    return result;
  }

  /** @brief 任务项 */
  std::vector<std::shared_ptr<TaskListItem>> items_;
};

} // namespace cppm
