#pragma once

#include <memory>
#include <string>
#include <vector>
#include "markdown_item.hpp"

namespace cppm {

/**
 * @brief 标题元素，支持 1~6 级
 *
 * 支持可选的自定义标题 ID（扩展语法 `{#custom-id}`）。
 */
class Heading : public MarkdownItem {
public:
  /**
   * @brief 构造标题元素
   * @param level 标题级别（1~6）
   */
  explicit Heading(int level) : level_(level) {}

  std::string toMarkdown() const override {
    std::string result(level_, '#');
    result += " ";
    for (auto& child : children_) {
      result += child->toMarkdown();
    }
    if (!id_.empty()) {
      result += " {#" + id_ + "}";
    }
    return result;
  }

  std::string toHtml() const override {
    std::string tag = "h" + std::to_string(level_);
    std::string result = "<" + tag;
    if (!id_.empty()) {
      result += " id=\"" + id_ + "\"";
    }
    result += ">";
    for (auto& child : children_) {
      result += child->toHtml();
    }
    result += "</" + tag + ">";
    return result;
  }

  /** @brief 标题级别（1~6） */
  int level_;
  /** @brief 行内元素列表 */
  std::vector<std::shared_ptr<MarkdownItem>> children_;
  /** @brief 可选的自定义标题 ID */
  std::string id_;
};

} // namespace cppm
