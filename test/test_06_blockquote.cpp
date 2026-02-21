#include "test_framework.hpp"
#include "../lib/cppm.hpp"

/// 测试组 6：引用块及嵌套
int main() {
  std::cout << "=== Test 06: Blockquotes ===" << std::endl;

  // 基本引用
  {
    auto doc = cppm::Markdown::parse("> Hello world");
    tf::check("Basic blockquote",
              doc.toHtml(),
              "<blockquote><p>Hello world</p></blockquote>");
  }

  // 多行引用
  {
    auto doc = cppm::Markdown::parse("> Line 1\n> Line 2\n> Line 3");
    tf::check("Multi-line blockquote",
              doc.toHtml(),
              "<blockquote><p>Line 1\nLine 2\nLine 3</p></blockquote>");
  }

  // 嵌套引用
  {
    auto doc = cppm::Markdown::parse("> Outer\n>> Inner\n> Back to outer");
    tf::check("Nested blockquote",
              doc.toHtml(),
              "<blockquote><p>Outer</p><blockquote><p>Inner</p></blockquote><p>Back to outer</p></blockquote>");
  }

  // 引用内包含粗体和斜体
  {
    auto doc = cppm::Markdown::parse("> This is **bold** and *italic*");
    tf::check("Blockquote with emphasis",
              doc.toHtml(),
              "<blockquote><p>This is <strong>bold</strong> and <em>italic</em></p></blockquote>");
  }

  // 引用内包含行内代码
  {
    auto doc = cppm::Markdown::parse("> Use `std::vector` here");
    tf::check("Blockquote with inline code",
              doc.toHtml(),
              "<blockquote><p>Use <code>std::vector</code> here</p></blockquote>");
  }

  // 引用内包含链接
  {
    auto doc = cppm::Markdown::parse("> Visit [Google](https://google.com)");
    tf::check("Blockquote with link",
              doc.toHtml(),
              "<blockquote><p>Visit <a href=\"https://google.com\">Google</a></p></blockquote>");
  }

  // 引用内包含数学公式
  {
    auto doc = cppm::Markdown::parse("> The equation $E=mc^2$ is important.");
    tf::check("Blockquote with inline math",
              doc.toHtml(),
              "<blockquote><p>The equation <span class=\"math inline\">E=mc^2</span> is important.</p></blockquote>");
  }

  // 引用后跟段落
  {
    auto doc = cppm::Markdown::parse("> Quote\n\nNormal paragraph.");
    tf::check("Blockquote followed by paragraph",
              doc.toHtml(),
              "<blockquote><p>Quote</p></blockquote><p>Normal paragraph.</p>");
  }

  // 引用内包含标题
  {
    auto doc = cppm::Markdown::parse("> # Heading in quote\n> Some text");
    tf::check("Blockquote containing heading",
              doc.toHtml(),
              "<blockquote><h1>Heading in quote</h1><p>Some text</p></blockquote>");
  }

  tf::summary();
  return tf::failed > 0 ? 1 : 0;
}
