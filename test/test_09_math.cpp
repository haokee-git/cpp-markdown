#include "test_framework.hpp"
#include "../lib/cppm.hpp"

/// 测试组 9：数学公式（行内和行间）
int main() {
  std::cout << "=== Test 09: Math (Inline & Block) ===" << std::endl;

  // 基本行内数学
  {
    auto doc = cppm::Markdown::parse("$x + y = z$");
    tf::check("Basic inline math",
              doc.toHtml(),
              "<p><span class=\"math inline\">x + y = z</span></p>");
  }

  // 复杂行内数学
  {
    auto doc = cppm::Markdown::parse("The result is $\\frac{a}{b} + \\sqrt{c}$.");
    tf::check("Complex inline math",
              doc.toHtml(),
              "<p>The result is <span class=\"math inline\">\\frac{a}{b} + \\sqrt{c}</span>.</p>");
  }

  // 多个行内数学
  {
    auto doc = cppm::Markdown::parse("If $a > 0$ and $b > 0$ then $a + b > 0$.");
    tf::check("Multiple inline math",
              doc.toHtml(),
              "<p>If <span class=\"math inline\">a &gt; 0</span> and <span class=\"math inline\">b &gt; 0</span> then <span class=\"math inline\">a + b &gt; 0</span>.</p>");
  }

  // 基本行间数学（多行形式）
  {
    auto doc = cppm::Markdown::parse("$$\nx^2 + y^2 = z^2\n$$");
    tf::check("Basic math block (multi-line)",
              doc.toHtml(),
              "<div class=\"math display\">x^2 + y^2 = z^2</div>");
  }

  // 行间数学多行表达式
  {
    auto doc = cppm::Markdown::parse("$$\n\\sum_{i=1}^{n} i\n= \\frac{n(n+1)}{2}\n$$");
    tf::check("Multi-line math block expression",
              doc.toHtml(),
              "<div class=\"math display\">\\sum_{i=1}^{n} i\n= \\frac{n(n+1)}{2}</div>");
  }

  // 行间数学 toMarkdown 往返
  {
    auto doc = cppm::Markdown::parse("$$\nE=mc^2\n$$");
    tf::check("Math block round-trip",
              doc.toMarkdown(),
              "$$\nE=mc^2\n$$");
  }

  // 行内数学 toMarkdown 往返
  {
    auto doc = cppm::Markdown::parse("Equation: $a^2 + b^2 = c^2$");
    tf::check("Inline math round-trip",
              doc.toMarkdown(),
              "Equation: $a^2 + b^2 = c^2$");
  }

  // 行间数学后跟段落
  {
    auto doc = cppm::Markdown::parse("$$\nf(x) = 0\n$$\n\nSolve for x.");
    tf::check("Math block followed by paragraph",
              doc.toHtml(),
              "<div class=\"math display\">f(x) = 0</div><p>Solve for x.</p>");
  }

  // 行间数学中的 HTML 转义
  {
    auto doc = cppm::Markdown::parse("$$\na < b & c > d\n$$");
    tf::check("Math block HTML escape",
              doc.toHtml(),
              "<div class=\"math display\">a &lt; b &amp; c &gt; d</div>");
  }

  // 标题后跟行间数学
  {
    auto doc = cppm::Markdown::parse("# Math\n\n$$\nx=1\n$$");
    tf::check("Heading followed by math block",
              doc.toHtml(),
              "<h1>Math</h1><div class=\"math display\">x=1</div>");
  }

  // KaTeX 引擎：行内数学输出定界符
  {
    auto doc = cppm::Markdown::parse("$x + y$");
    doc.setMathEngine(cppm::MathEngine::KaTeX);
    tf::check("KaTeX inline math",
              doc.toHtml(),
              "<p>\\(x + y\\)</p>");
  }

  // KaTeX 引擎：行间数学输出定界符
  {
    auto doc = cppm::Markdown::parse("$$\na^2 + b^2\n$$");
    doc.setMathEngine(cppm::MathEngine::KaTeX);
    tf::check("KaTeX math block",
              doc.toHtml(),
              "\\[a^2 + b^2\\]");
  }

  // KaTeX 引擎：不对特殊字符做 HTML 转义
  {
    auto doc = cppm::Markdown::parse("$a > 0$");
    doc.setMathEngine(cppm::MathEngine::KaTeX);
    tf::check("KaTeX inline math no escape",
              doc.toHtml(),
              "<p>\\(a > 0\\)</p>");
  }

  // MathJax 引擎：行内数学输出定界符
  {
    auto doc = cppm::Markdown::parse("$E=mc^2$");
    doc.setMathEngine(cppm::MathEngine::MathJax);
    tf::check("MathJax inline math",
              doc.toHtml(),
              "<p>\\(E=mc^2\\)</p>");
  }

  // MathJax 引擎：行间数学输出定界符
  {
    auto doc = cppm::Markdown::parse("$$\n\\int_0^1 f(x)\\,dx\n$$");
    doc.setMathEngine(cppm::MathEngine::MathJax);
    tf::check("MathJax math block",
              doc.toHtml(),
              "\\[\\int_0^1 f(x)\\,dx\\]");
  }

  // mathScripts()：None 返回空
  {
    auto doc = cppm::Markdown::parse("");
    tf::check("mathScripts None is empty",
              doc.mathScripts(),
              "");
  }

  // mathScripts()：KaTeX 包含 katex 关键字
  {
    auto doc = cppm::Markdown::parse("");
    doc.setMathEngine(cppm::MathEngine::KaTeX);
    std::string scripts = doc.mathScripts();
    tf::check("mathScripts KaTeX contains katex",
              scripts.find("katex") != std::string::npos ? "true" : "false",
              "true");
  }

  // mathScripts()：MathJax 包含 mathjax 关键字
  {
    auto doc = cppm::Markdown::parse("");
    doc.setMathEngine(cppm::MathEngine::MathJax);
    std::string scripts = doc.mathScripts();
    tf::check("mathScripts MathJax contains mathjax",
              scripts.find("mathjax") != std::string::npos ? "true" : "false",
              "true");
  }

  // 引擎切换后恢复：默认 None 不受其他文档影响
  {
    auto doc1 = cppm::Markdown::parse("$x$");
    doc1.setMathEngine(cppm::MathEngine::KaTeX);
    doc1.toHtml();

    auto doc2 = cppm::Markdown::parse("$y$");
    tf::check("Engine restore after toHtml",
              doc2.toHtml(),
              "<p><span class=\"math inline\">y</span></p>");
  }

  tf::summary();
  return tf::failed > 0 ? 1 : 0;
}
