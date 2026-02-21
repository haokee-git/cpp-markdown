#include "test_framework.hpp"
#include "../lib/cppm.hpp"

/// 测试组 3：粗体、斜体、粗斜体嵌套
int main() {
  std::cout << "=== Test 03: Emphasis (Bold/Italic/BoldItalic) ===" << std::endl;

  // 基本粗体
  {
    auto doc = cppm::Markdown::parse("**bold text**");
    tf::check("Basic bold",
              doc.toHtml(),
              "<p><strong>bold text</strong></p>");
  }

  // 基本斜体
  {
    auto doc = cppm::Markdown::parse("*italic text*");
    tf::check("Basic italic",
              doc.toHtml(),
              "<p><em>italic text</em></p>");
  }

  // 基本粗斜体
  {
    auto doc = cppm::Markdown::parse("***bold italic***");
    tf::check("Basic bold italic",
              doc.toHtml(),
              "<p><strong><em>bold italic</em></strong></p>");
  }

  // 粗体内嵌斜体
  {
    auto doc = cppm::Markdown::parse("**bold and *nested italic* here**");
    tf::check("Bold wrapping italic",
              doc.toHtml(),
              "<p><strong>bold and <em>nested italic</em> here</strong></p>");
  }

  // 连续粗体和斜体
  {
    auto doc = cppm::Markdown::parse("**bold** then *italic*");
    tf::check("Bold then italic separately",
              doc.toHtml(),
              "<p><strong>bold</strong> then <em>italic</em></p>");
  }

  // 粗体内嵌行内代码
  {
    auto doc = cppm::Markdown::parse("**use `code` here**");
    tf::check("Bold wrapping inline code",
              doc.toHtml(),
              "<p><strong>use <code>code</code> here</strong></p>");
  }

  // 粗体内嵌链接
  {
    auto doc = cppm::Markdown::parse("**click [here](url)**");
    tf::check("Bold wrapping link",
              doc.toHtml(),
              "<p><strong>click <a href=\"url\">here</a></strong></p>");
  }

  // 斜体内嵌行内数学
  {
    auto doc = cppm::Markdown::parse("*the formula $E=mc^2$*");
    tf::check("Italic wrapping inline math",
              doc.toHtml(),
              "<p><em>the formula <span class=\"math inline\">E=mc^2</span></em></p>");
  }

  // 粗斜体 toMarkdown 往返
  {
    auto doc = cppm::Markdown::parse("***bold italic***");
    tf::check("Bold italic round-trip",
              doc.toMarkdown(),
              "***bold italic***");
  }

  // 粗体内嵌删除线
  {
    auto doc = cppm::Markdown::parse("**not ~~deleted~~ text**");
    tf::check("Bold wrapping strikethrough",
              doc.toHtml(),
              "<p><strong>not <del>deleted</del> text</strong></p>");
  }

  tf::summary();
  return tf::failed > 0 ? 1 : 0;
}
