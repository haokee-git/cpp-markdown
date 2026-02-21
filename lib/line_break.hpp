#pragma once

#include <string>
#include "markdown_item.hpp"

namespace cppm {

/**
 * @brief 硬换行元素
 *
 * 行尾两个空格或 `<br>` 产生的硬换行。
 */
class LineBreak : public MarkdownItem {
public:
  std::string toMarkdown() const override {
    return "  \n";
  }

  std::string toHtml() const override {
    return "<br />";
  }
};

} // namespace cppm
