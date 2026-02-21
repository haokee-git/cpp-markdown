#pragma once

#include <memory>
#include <string>
#include <vector>
#include "markdown_item.hpp"
#include "definition_item.hpp"

namespace cppm {

/**
 * @brief 定义列表元素（扩展语法）
 */
class DefinitionList : public MarkdownItem {
public:
  std::string toMarkdown() const override {
    std::string result;
    for (size_t i = 0; i < items_.size(); ++i) {
      result += items_[i]->toMarkdown();
      if (i + 1 < items_.size()) {
        result += "\n";
      }
    }
    return result;
  }

  std::string toHtml() const override {
    std::string result = "<dl>";
    for (auto& item : items_) {
      result += item->toHtml();
    }
    result += "</dl>";
    return result;
  }

  /** @brief 定义项列表 */
  std::vector<std::shared_ptr<DefinitionItem>> items_;
};

} // namespace cppm
