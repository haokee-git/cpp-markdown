#pragma once

#include <memory>
#include <string>
#include <vector>
#include "markdown_item.hpp"
#include "list_item.hpp"

namespace cppm {

/**
 * @brief 无序列表元素
 */
class UnorderedList : public MarkdownItem {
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

  /** @brief 列表项 */
  std::vector<std::shared_ptr<ListItem>> items_;
};

} // namespace cppm
