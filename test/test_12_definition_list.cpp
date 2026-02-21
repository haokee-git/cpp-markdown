#include "test_framework.hpp"
#include "../lib/cppm.hpp"

/// 测试组 12：定义列表
int main() {
  std::cout << "=== Test 12: Definition Lists ===" << std::endl;

  // 基本定义列表
  {
    auto doc = cppm::Markdown::parse("Term\n: Definition");
    tf::check("Basic definition list",
              doc.toHtml(),
              "<dl><dt>Term</dt><dd>Definition</dd></dl>");
  }

  // 多个定义
  {
    auto doc = cppm::Markdown::parse("Word\n: Meaning 1\n: Meaning 2");
    tf::check("Multiple definitions",
              doc.toHtml(),
              "<dl><dt>Word</dt><dd>Meaning 1</dd><dd>Meaning 2</dd></dl>");
  }

  // 多个定义项
  {
    auto doc = cppm::Markdown::parse("Term1\n: Def1\nTerm2\n: Def2");
    tf::check("Multiple definition items",
              doc.toHtml(),
              "<dl><dt>Term1</dt><dd>Def1</dd><dt>Term2</dt><dd>Def2</dd></dl>");
  }

  // 术语包含粗体
  {
    auto doc = cppm::Markdown::parse("**Bold Term**\n: The definition");
    tf::check("Definition term with bold",
              doc.toHtml(),
              "<dl><dt><strong>Bold Term</strong></dt><dd>The definition</dd></dl>");
  }

  // 定义内容包含行内代码
  {
    auto doc = cppm::Markdown::parse("Function\n: Use `printf()` to print");
    tf::check("Definition with inline code",
              doc.toHtml(),
              "<dl><dt>Function</dt><dd>Use <code>printf()</code> to print</dd></dl>");
  }

  // 定义内容包含链接
  {
    auto doc = cppm::Markdown::parse("Search Engine\n: [Google](https://google.com)");
    tf::check("Definition with link",
              doc.toHtml(),
              "<dl><dt>Search Engine</dt><dd><a href=\"https://google.com\">Google</a></dd></dl>");
  }

  // 定义内容包含数学
  {
    auto doc = cppm::Markdown::parse("Equation\n: $a^2 + b^2 = c^2$");
    tf::check("Definition with math",
              doc.toHtml(),
              "<dl><dt>Equation</dt><dd><span class=\"math inline\">a^2 + b^2 = c^2</span></dd></dl>");
  }

  tf::summary();
  return tf::failed > 0 ? 1 : 0;
}
