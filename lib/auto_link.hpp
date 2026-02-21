#pragma once

#include <string>
#include "markdown_item.hpp"

namespace cppm {

/**
 * @brief 自动链接元素（扩展语法）
 *
 * 裸 URL 自动转为超链接。
 */
class AutoLink : public MarkdownItem {
public:
  /**
   * @brief 构造自动链接元素
   * @param url 链接地址
   */
  explicit AutoLink(const std::string& url) : url_(url) {}

  std::string toMarkdown() const override {
    return url_;
  }

  std::string toHtml() const override {
    return "<a href=\"" + url_ + "\">" + url_ + "</a>";
  }

  /** @brief 链接地址 */
  std::string url_;
};

} // namespace cppm
