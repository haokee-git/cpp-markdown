#pragma once

#include <string>
#include "markdown_item.hpp"

namespace cppm {

/**
 * @brief 脚注引用元素（扩展语法）
 *
 * 引用文档中定义的脚注，渲染为上标链接。
 */
class FootnoteRef : public MarkdownItem {
public:
  /**
   * @brief 构造脚注引用元素
   * @param id 对应脚注的标识符
   */
  explicit FootnoteRef(const std::string& id) : id_(id) {}

  std::string toMarkdown() const override {
    return "[^" + id_ + "]";
  }

  std::string toHtml() const override {
    return "<sup><a href=\"#fn-" + id_ + "\">" + id_ + "</a></sup>";
  }

  /** @brief 对应脚注的标识符 */
  std::string id_;
};

} // namespace cppm
