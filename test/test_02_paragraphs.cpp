#include "test_framework.hpp"
#include "../lib/cppm.hpp"

/// 测试组 2：段落元素
int main() {
  std::cout << "=== Test 02: Paragraphs ===" << std::endl;

  // 基本段落
  {
    auto doc = cppm::Markdown::parse("Hello world.");
    tf::check("Simple paragraph",
              doc.toHtml(),
              "<p>Hello world.</p>");
  }

  // 多段落（空行分隔）
  {
    auto doc = cppm::Markdown::parse("First paragraph.\n\nSecond paragraph.");
    tf::check("Multiple paragraphs",
              doc.toHtml(),
              "<p>First paragraph.</p><p>Second paragraph.</p>");
  }

  // 段落内多行文本合并
  {
    auto doc = cppm::Markdown::parse("Line one\nLine two\nLine three");
    tf::check("Multi-line paragraph",
              doc.toHtml(),
              "<p>Line one\nLine two\nLine three</p>");
  }

  // 段落中混合粗体、斜体、行内代码
  {
    auto doc = cppm::Markdown::parse("This is **bold**, *italic*, and `code`.");
    tf::check("Paragraph with mixed inline",
              doc.toHtml(),
              "<p>This is <strong>bold</strong>, <em>italic</em>, and <code>code</code>.</p>");
  }

  // 段落中包含链接和图片
  {
    auto doc = cppm::Markdown::parse("See [link](url) and ![img](pic.png).");
    tf::check("Paragraph with link and image",
              doc.toHtml(),
              "<p>See <a href=\"url\">link</a> and <img src=\"pic.png\" alt=\"img\" />.</p>");
  }

  // 段落中包含删除线、高亮、上下标
  {
    auto doc = cppm::Markdown::parse("~~old~~ ==new== H~2~O x^2^");
    tf::check("Paragraph with strikethrough, highlight, sub, sup",
              doc.toHtml(),
              "<p><del>old</del> <mark>new</mark> H<sub>2</sub>O x<sup>2</sup></p>");
  }

  // 段落中包含行内数学
  {
    auto doc = cppm::Markdown::parse("The formula $a^2 + b^2 = c^2$ is famous.");
    tf::check("Paragraph with inline math",
              doc.toHtml(),
              "<p>The formula <span class=\"math inline\">a^2 + b^2 = c^2</span> is famous.</p>");
  }

  // HTML 转义
  {
    auto doc = cppm::Markdown::parse("Use <div> & \"quotes\" in text.");
    tf::check("HTML escaping in paragraph",
              doc.toHtml(),
              "<p>Use <div> &amp; &quot;quotes&quot; in text.</p>");
  }

  tf::summary();
  return tf::failed > 0 ? 1 : 0;
}
