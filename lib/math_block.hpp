#pragma once

#include <string>
#include "markdown_item.hpp"
#include "math_engine.hpp"

namespace cppm {

/**
 * @brief 行间数学公式元素（块级）
 *
 * 使用 `$$` 包裹的 LaTeX 数学公式块。
 * 根据 MathConfig 中设置的渲染引擎，输出不同格式的 HTML：
 * - None：`<div class="math display">表达式</div>`
 * - KaTeX/MathJax：`\[表达式\]`
 */
class MathBlock : public MarkdownItem {
public:
  /**
   * @brief 构造行间数学公式元素
   * @param expr LaTeX 数学表达式
   */
  explicit MathBlock(const std::string& expr) : expr_(expr) {}

  std::string toMarkdown() const override {
    return "$$\n" + expr_ + "\n$$";
  }

  std::string toHtml() const override {
    MathEngine engine = MathConfig::engine();
    if (engine == MathEngine::KaTeX || engine == MathEngine::MathJax) {
      return "\\[" + expr_ + "\\]";
    }
    return "<div class=\"math display\">" + escapeHtml(expr_) + "</div>";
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
