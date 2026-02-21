#pragma once

#include <string>
#include "markdown_item.hpp"

namespace cppm {

/**
 * @brief 水平分隔线元素
 */
class HorizontalRule : public MarkdownItem {
public:
  std::string toMarkdown() const override {
    return "---";
  }

  std::string toHtml() const override {
    return "<hr />";
  }
};

} // namespace cppm
