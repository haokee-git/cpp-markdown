#pragma once

#include <memory>
#include <string>
#include <vector>
#include "markdown_item.hpp"
#include "list_item.hpp"

namespace cppm {

/**
 * @brief 有序列表元素
 *
 * 支持自定义起始编号。
 */
class OrderedList : public MarkdownItem {
public:
  OrderedList() : start_(1) {}

  std::string toMarkdown() const override {
    std::string result;
    for (size_t i = 0; i < items_.size(); ++i) {
      result += std::to_string(start_ + static_cast<int>(i)) + ". ";
      result += items_[i]->toMarkdown();
      if (i + 1 < items_.size()) {
        result += "\n";
      }
    }
    return result;
  }

  std::string toHtml() const override {
    std::string result = "<ol";
    if (start_ != 1) {
      result += " start=\"" + std::to_string(start_) + "\"";
    }
    result += ">";
    for (auto& item : items_) {
      result += item->toHtml();
    }
    result += "</ol>";
    return result;
  }

  /** @brief 列表项 */
  std::vector<std::shared_ptr<ListItem>> items_;
  /** @brief 起始编号（默认为 1） */
  int start_;
};

} // namespace cppm
