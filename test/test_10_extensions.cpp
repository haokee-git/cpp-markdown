#include "test_framework.hpp"
#include "../lib/cppm.hpp"

/// 测试组 10：扩展语法（删除线、高亮、上下标、Emoji、转义字符、内嵌 HTML）
int main() {
  std::cout << "=== Test 10: Extended Syntax ===" << std::endl;

  // 删除线
  {
    auto doc = cppm::Markdown::parse("~~deleted~~");
    tf::check("Strikethrough",
              doc.toHtml(),
              "<p><del>deleted</del></p>");
  }

  // 高亮
  {
    auto doc = cppm::Markdown::parse("==highlighted==");
    tf::check("Highlight",
              doc.toHtml(),
              "<p><mark>highlighted</mark></p>");
  }

  // 下标
  {
    auto doc = cppm::Markdown::parse("H~2~O");
    tf::check("Subscript",
              doc.toHtml(),
              "<p>H<sub>2</sub>O</p>");
  }

  // 上标
  {
    auto doc = cppm::Markdown::parse("x^2^ + y^2^");
    tf::check("Superscript",
              doc.toHtml(),
              "<p>x<sup>2</sup> + y<sup>2</sup></p>");
  }

  // Emoji
  {
    auto doc = cppm::Markdown::parse(":smile: :heart: :fire:");
    tf::check("Emoji shortcodes",
              doc.toHtml(),
              "<p>\xF0\x9F\x98\x84 \xE2\x9D\xA4\xEF\xB8\x8F \xF0\x9F\x94\xA5</p>");
  }

  // 未知 Emoji 原样保留
  {
    auto doc = cppm::Markdown::parse(":unknown_emoji:");
    tf::check("Unknown emoji passthrough",
              doc.toHtml(),
              "<p>:unknown_emoji:</p>");
  }

  // 转义字符
  {
    auto doc = cppm::Markdown::parse("\\*not italic\\* and \\#not heading");
    tf::check("Escaped characters",
              doc.toHtml(),
              "<p>*not italic* and #not heading</p>");
  }

  // 多种转义字符
  {
    auto doc = cppm::Markdown::parse("\\< \\> \\& \\\"");
    tf::check("Escaped HTML chars",
              doc.toHtml(),
              "<p>&lt; &gt; &amp; &quot;</p>");
  }

  // 内嵌 HTML
  {
    auto doc = cppm::Markdown::parse("Text <span style=\"color:red\">red</span> end.");
    tf::check("Inline HTML passthrough",
              doc.toHtml(),
              "<p>Text <span style=\"color:red\">red</span> end.</p>");
  }

  // 脚注引用
  {
    auto doc = cppm::Markdown::parse("See this[^note1].");
    tf::check("Footnote reference",
              doc.toHtml(),
              "<p>See this<sup><a href=\"#fn-note1\">note1</a></sup>.</p>");
  }

  // 脚注定义
  {
    auto doc = cppm::Markdown::parse("[^1]: This is the footnote content.");
    tf::check("Footnote definition",
              doc.toHtml(),
              "<div id=\"fn-1\" class=\"footnote\"><p><sup>1</sup> This is the footnote content.</p></div>");
  }

  // 删除线内嵌粗体
  {
    auto doc = cppm::Markdown::parse("~~**bold deleted**~~");
    tf::check("Strikethrough wrapping bold",
              doc.toHtml(),
              "<p><del><strong>bold deleted</strong></del></p>");
  }

  // 高亮内嵌斜体
  {
    auto doc = cppm::Markdown::parse("==*italic highlighted*==");
    tf::check("Highlight wrapping italic",
              doc.toHtml(),
              "<p><mark><em>italic highlighted</em></mark></p>");
  }

  // 删除线 toMarkdown 往返
  {
    auto doc = cppm::Markdown::parse("~~deleted~~");
    tf::check("Strikethrough round-trip",
              doc.toMarkdown(),
              "~~deleted~~");
  }

  // 高亮 toMarkdown 往返
  {
    auto doc = cppm::Markdown::parse("==highlighted==");
    tf::check("Highlight round-trip",
              doc.toMarkdown(),
              "==highlighted==");
  }

  tf::summary();
  return tf::failed > 0 ? 1 : 0;
}
