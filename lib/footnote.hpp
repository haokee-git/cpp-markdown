#pragma once

#include <memory>
#include <string>
#include <vector>
#include "markdown_item.hpp"

namespace cppm {

/**
 * @brief 脚注定义元素（扩展语法）
 *
 * 渲染时收集到文档末尾统一输出。
 */
class Footnote : public MarkdownItem {
public:
  /**
   * @brief 构造脚注定义元素
   * @param id 脚注标识符
   */
  explicit Footnote(const std::string& id) : id_(id) {}

  std::string toMarkdown() const override {
    std::string result = "[^" + id_ + "]: ";
    for (auto& child : children_) {
      result += child->toMarkdown();
    }
    return result;
  }

  std::string toHtml() const override {
    std::string result = "<div id=\"fn-" + id_ + "\" class=\"footnote\"><p>";
    result += "<sup>" + id_ + "</sup> ";
    for (auto& child : children_) {
      result += child->toHtml();
    }
    result += "</p></div>";
    return result;
  }

  /** @brief 脚注标识符 */
  std::string id_;
  /** @brief 脚注内容（行内元素列表） */
  std::vector<std::shared_ptr<MarkdownItem>> children_;
};

} // namespace cppm
