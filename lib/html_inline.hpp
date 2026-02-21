#pragma once

#include <string>
#include "markdown_item.hpp"

namespace cppm {

/**
 * @brief 内嵌的原始 HTML 标签
 *
 * 直接透传不做解析，Markdown 和 HTML 输出均原样输出。
 */
class HtmlInline : public MarkdownItem {
public:
  /**
   * @brief 构造内嵌 HTML 元素
   * @param html 原始 HTML 内容
   */
  explicit HtmlInline(const std::string& html) : html_(html) {}

  std::string toMarkdown() const override {
    return html_;
  }

  std::string toHtml() const override {
    return html_;
  }

  /** @brief 原始 HTML 内容 */
  std::string html_;
};

} // namespace cppm
