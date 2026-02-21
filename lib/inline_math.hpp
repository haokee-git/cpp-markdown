#pragma once

#include <string>
#include "markdown_item.hpp"
#include "math_engine.hpp"

namespace cppm {

/**
 * @brief 行内数学公式元素
 *
 * 使用单个 `$` 包裹的 LaTeX 数学公式。
 * 根据 MathConfig 中设置的渲染引擎，输出不同格式的 HTML：
 * - None：`<span class="math inline">表达式</span>`
 * - KaTeX/MathJax：`\(表达式\)`
 */
class InlineMath : public MarkdownItem {
public:
  /**
   * @brief 构造行内数学公式元素
   * @param expr LaTeX 数学表达式
   */
  explicit InlineMath(const std::string& expr) : expr_(expr) {}

  std::string toMarkdown() const override {
    return "$" + expr_ + "$";
  }

  std::string toHtml() const override {
    MathEngine engine = MathConfig::engine();
    if (engine == MathEngine::KaTeX || engine == MathEngine::MathJax) {
      return "\\(" + expr_ + "\\)";
    }
    return "<span class=\"math inline\">" + escapeHtml(expr_) + "</span>";
  }

  /** @brief LaTeX 数学表达式 */
  std::string expr_;

private:
  static std::string escapeHtml(const std::string& s) {
    std::string result;
    result.reserve(s.size());
    for (char c : s) {
      switch (c) {
        case '<': result += "&lt;"; break;
        case '>': result += "&gt;"; break;
        case '&': result += "&amp;"; break;
        case '"': result += "&quot;"; break;
        default: result += c; break;
      }
    }
    return result;
  }
};

} // namespace cppm
