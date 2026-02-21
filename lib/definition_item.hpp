#pragma once

#include <memory>
#include <string>
#include <vector>
#include "markdown_item.hpp"

namespace cppm {

/**
 * @brief 定义列表项元素
 *
 * 包含一个术语和一个或多个定义内容。
 */
class DefinitionItem : public MarkdownItem {
public:
  std::string toMarkdown() const override {
    std::string result;
    for (auto& t : term_) {
      result += t->toMarkdown();
    }
    result += "\n";
    for (size_t i = 0; i < definitions_.size(); ++i) {
      result += ": ";
      for (auto& d : definitions_[i]) {
        result += d->toMarkdown();
      }
      if (i + 1 < definitions_.size()) {
        result += "\n";
      }
    }
    return result;
  }

  std::string toHtml() const override {
    std::string result = "<dt>";
    for (auto& t : term_) {
      result += t->toHtml();
    }
    result += "</dt>";
    for (auto& def : definitions_) {
      result += "<dd>";
      for (auto& d : def) {
        result += d->toHtml();
      }
      result += "</dd>";
    }
    return result;
  }

  /** @brief 术语（行内元素列表） */
  std::vector<std::shared_ptr<MarkdownItem>> term_;
  /** @brief 定义内容列表，每条定义为行内元素列表 */
  std::vector<std::vector<std::shared_ptr<MarkdownItem>>> definitions_;
};

} // namespace cppm
