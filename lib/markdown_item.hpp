#pragma once

#include <string>

namespace cppm {

/**
 * @brief 所有 Markdown 元素的抽象基类
 *
 * 定义了所有 Markdown 元素必须实现的接口，
 * 包括序列化为 Markdown 字符串和渲染为 HTML 字符串。
 */
class MarkdownItem {
public:
  virtual ~MarkdownItem() = default;

  /**
   * @brief 以 Markdown 形式返回元素对应字符串
   * @return Markdown 格式的字符串
   */
  virtual std::string toMarkdown() const = 0;

  /**
   * @brief 以 HTML 形式返回元素对应字符串
   * @return HTML 格式的字符串
   */
  virtual std::string toHtml() const = 0;
};

} // namespace cppm
