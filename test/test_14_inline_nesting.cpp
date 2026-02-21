#include "test_framework.hpp"
#include "../lib/cppm.hpp"

/// 测试组 14：复杂行内元素嵌套
int main() {
  std::cout << "=== Test 14: Complex Inline Nesting ===" << std::endl;

  // 粗体内嵌斜体和行内代码
  {
    auto doc = cppm::Markdown::parse("**bold *italic* `code`**");
    tf::check("Bold wrapping italic + code",
              doc.toHtml(),
              "<p><strong>bold <em>italic</em> <code>code</code></strong></p>");
  }

  // 链接文本中包含粗体和斜体
  {
    auto doc = cppm::Markdown::parse("[**bold** and *italic*](url)");
    tf::check("Link with bold+italic text",
              doc.toHtml(),
              "<p><a href=\"url\"><strong>bold</strong> and <em>italic</em></a></p>");
  }

  // 删除线内嵌高亮
  {
    auto doc = cppm::Markdown::parse("~~strike ==highlight== end~~");
    tf::check("Strikethrough wrapping highlight",
              doc.toHtml(),
              "<p><del>strike <mark>highlight</mark> end</del></p>");
  }

  // 粗体内嵌链接和数学
  {
    auto doc = cppm::Markdown::parse("**See [link](url) and $x^2$**");
    tf::check("Bold wrapping link + math",
              doc.toHtml(),
              "<p><strong>See <a href=\"url\">link</a> and <span class=\"math inline\">x^2</span></strong></p>");
  }

  // 斜体内嵌删除线
  {
    auto doc = cppm::Markdown::parse("*italic ~~strike~~ end*");
    tf::check("Italic wrapping strikethrough",
              doc.toHtml(),
              "<p><em>italic <del>strike</del> end</em></p>");
  }

  // 高亮内嵌粗体和行内代码
  {
    auto doc = cppm::Markdown::parse("==highlight **bold** `code`==");
    tf::check("Highlight wrapping bold + code",
              doc.toHtml(),
              "<p><mark>highlight <strong>bold</strong> <code>code</code></mark></p>");
  }

  // 粗体内嵌 Emoji
  {
    auto doc = cppm::Markdown::parse("**great :thumbsup:**");
    tf::check("Bold wrapping emoji",
              doc.toHtml(),
              "<p><strong>great \xF0\x9F\x91\x8D</strong></p>");
  }

  // 链接内嵌行内数学
  {
    auto doc = cppm::Markdown::parse("[formula $x^2$](url)");
    tf::check("Link wrapping inline math",
              doc.toHtml(),
              "<p><a href=\"url\">formula <span class=\"math inline\">x^2</span></a></p>");
  }

  // 粗体内嵌上标下标
  {
    auto doc = cppm::Markdown::parse("**H~2~O and x^2^**");
    tf::check("Bold wrapping sub+sup",
              doc.toHtml(),
              "<p><strong>H<sub>2</sub>O and x<sup>2</sup></strong></p>");
  }

  // 混合：粗体+斜体+删除线+高亮+代码+链接+数学
  {
    auto doc = cppm::Markdown::parse("**bold** *italic* ~~strike~~ ==mark== `code` [link](u) $math$");
    tf::check("All inline types in one paragraph",
              doc.toHtml(),
              "<p><strong>bold</strong> <em>italic</em> <del>strike</del> "
              "<mark>mark</mark> <code>code</code> <a href=\"u\">link</a> "
              "<span class=\"math inline\">math</span></p>");
  }

  // 转义阻止格式化
  {
    auto doc = cppm::Markdown::parse("\\*not italic\\* and \\`not code\\`");
    tf::check("Escaped chars prevent formatting",
              doc.toHtml(),
              "<p>*not italic* and `not code`</p>");
  }

  // 内嵌 HTML 与粗体混合
  {
    auto doc = cppm::Markdown::parse("**<span>html</span> bold**");
    tf::check("Bold wrapping inline HTML",
              doc.toHtml(),
              "<p><strong><span>html</span> bold</strong></p>");
  }

  tf::summary();
  return tf::failed > 0 ? 1 : 0;
}
