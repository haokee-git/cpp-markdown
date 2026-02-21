#include "test_framework.hpp"
#include "../lib/cppm.hpp"

/// 测试组 13：复杂块级嵌套
int main() {
  std::cout << "=== Test 13: Complex Block Nesting ===" << std::endl;

  // 引用内包含无序列表
  {
    auto doc = cppm::Markdown::parse("> - Item A\n> - Item B");
    tf::check("Blockquote containing unordered list",
              doc.toHtml(),
              "<blockquote><ul><li><p>Item A</p></li><li><p>Item B</p></li></ul></blockquote>");
  }

  // 引用内包含有序列表
  {
    auto doc = cppm::Markdown::parse("> 1. First\n> 2. Second");
    tf::check("Blockquote containing ordered list",
              doc.toHtml(),
              "<blockquote><ol><li><p>First</p></li><li><p>Second</p></li></ol></blockquote>");
  }

  // 引用内包含代码块
  {
    auto doc = cppm::Markdown::parse("> ```cpp\n> int x = 1;\n> ```");
    tf::check("Blockquote containing code block",
              doc.toHtml(),
              "<blockquote><pre><code class=\"language-cpp\">int x = 1;</code></pre></blockquote>");
  }

  // 引用内包含表格
  {
    auto doc = cppm::Markdown::parse("> | A | B |\n> | --- | --- |\n> | 1 | 2 |");
    tf::check("Blockquote containing table",
              doc.toHtml(),
              "<blockquote><table><thead><tr><th>A</th><th>B</th></tr></thead>"
              "<tbody><tr><td>1</td><td>2</td></tr></tbody></table></blockquote>");
  }

  // 引用内包含水平线
  {
    auto doc = cppm::Markdown::parse("> Above\n> ---\n> Below");
    tf::check("Blockquote containing HR",
              doc.toHtml(),
              "<blockquote><p>Above</p><hr /><p>Below</p></blockquote>");
  }

  // 引用内包含数学块
  {
    auto doc = cppm::Markdown::parse("> $$\n> E=mc^2\n> $$");
    tf::check("Blockquote containing math block",
              doc.toHtml(),
              "<blockquote><div class=\"math display\">E=mc^2</div></blockquote>");
  }

  // 标题 + 段落 + 列表 + 代码块 + 分隔线 混合文档
  {
    auto doc = cppm::Markdown::parse(
        "# Title\n\n"
        "A paragraph with **bold**.\n\n"
        "- Item 1\n- Item 2\n\n"
        "```cpp\nint x;\n```\n\n"
        "---\n\n"
        "End.");
    tf::check("Mixed document (heading+para+list+code+hr)",
              doc.toHtml(),
              "<h1>Title</h1>"
              "<p>A paragraph with <strong>bold</strong>.</p>"
              "<ul><li><p>Item 1</p></li><li><p>Item 2</p></li></ul>"
              "<pre><code class=\"language-cpp\">int x;</code></pre>"
              "<hr />"
              "<p>End.</p>");
  }

  // 引用嵌套引用嵌套标题
  {
    auto doc = cppm::Markdown::parse("> Outer\n>> ## Inner heading\n>> Inner text");
    tf::check("Nested blockquote with heading inside",
              doc.toHtml(),
              "<blockquote><p>Outer</p><blockquote>"
              "<h2>Inner heading</h2><p>Inner text</p>"
              "</blockquote></blockquote>");
  }

  // 段落 + 行间数学 + 段落
  {
    auto doc = cppm::Markdown::parse("Before math.\n\n$$\nx = 1\n$$\n\nAfter math.");
    tf::check("Paragraph + math block + paragraph",
              doc.toHtml(),
              "<p>Before math.</p>"
              "<div class=\"math display\">x = 1</div>"
              "<p>After math.</p>");
  }

  // 表格后跟列表
  {
    auto doc = cppm::Markdown::parse(
        "| A |\n| --- |\n| 1 |\n\n- Item");
    tf::check("Table followed by list",
              doc.toHtml(),
              "<table><thead><tr><th>A</th></tr></thead>"
              "<tbody><tr><td>1</td></tr></tbody></table>"
              "<ul><li><p>Item</p></li></ul>");
  }

  // 引用内包含任务列表
  {
    auto doc = cppm::Markdown::parse("> - [x] Done\n> - [ ] Todo");
    tf::check("Blockquote containing task list",
              doc.toHtml(),
              "<blockquote><ul>"
              "<li><input type=\"checkbox\" checked disabled /> Done</li>"
              "<li><input type=\"checkbox\" disabled /> Todo</li>"
              "</ul></blockquote>");
  }

  // 代码块 + 表格 + 有序列表
  {
    auto doc = cppm::Markdown::parse(
        "```\ncode\n```\n\n"
        "| H |\n| --- |\n| D |\n\n"
        "1. One\n2. Two");
    tf::check("Code block + table + ordered list",
              doc.toHtml(),
              "<pre><code>code</code></pre>"
              "<table><thead><tr><th>H</th></tr></thead>"
              "<tbody><tr><td>D</td></tr></tbody></table>"
              "<ol><li><p>One</p></li><li><p>Two</p></li></ol>");
  }

  tf::summary();
  return tf::failed > 0 ? 1 : 0;
}
