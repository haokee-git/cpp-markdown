#include "test_framework.hpp"
#include "../lib/cppm.hpp"

/// 测试组 1：标题元素
int main() {
  std::cout << "=== Test 01: Headings ===" << std::endl;

  // 基本 1~6 级标题
  {
    auto doc = cppm::Markdown::parse("# H1\n## H2\n### H3\n#### H4\n##### H5\n###### H6");
    tf::check("All 6 heading levels HTML",
              doc.toHtml(),
              "<h1>H1</h1><h2>H2</h2><h3>H3</h3><h4>H4</h4><h5>H5</h5><h6>H6</h6>");
  }

  // 标题带自定义 ID
  {
    auto doc = cppm::Markdown::parse("## My Section {#sec-1}");
    tf::check("Heading with custom ID",
              doc.toHtml(),
              "<h2 id=\"sec-1\">My Section</h2>");
  }

  // 标题中包含行内格式
  {
    auto doc = cppm::Markdown::parse("# **Bold** and *italic* title");
    tf::check("Heading with inline emphasis",
              doc.toHtml(),
              "<h1><strong>Bold</strong> and <em>italic</em> title</h1>");
  }

  // 标题中包含行内代码
  {
    auto doc = cppm::Markdown::parse("### The `main()` function");
    tf::check("Heading with inline code",
              doc.toHtml(),
              "<h3>The <code>main()</code> function</h3>");
  }

  // 标题中包含链接
  {
    auto doc = cppm::Markdown::parse("## Visit [Google](https://google.com)");
    tf::check("Heading with link",
              doc.toHtml(),
              "<h2>Visit <a href=\"https://google.com\">Google</a></h2>");
  }

  // 标题中包含数学公式
  {
    auto doc = cppm::Markdown::parse("# Euler: $e^{i\\pi}+1=0$");
    tf::check("Heading with inline math",
              doc.toHtml(),
              "<h1>Euler: <span class=\"math inline\">e^{i\\pi}+1=0</span></h1>");
  }

  // 标题中包含 Emoji
  {
    auto doc = cppm::Markdown::parse("# Hello :wave:");
    tf::check("Heading with emoji",
              doc.toHtml(),
              "<h1>Hello \xF0\x9F\x91\x8B</h1>");
  }

  // 标题 toMarkdown 往返
  {
    auto doc = cppm::Markdown::parse("### Title {#my-id}");
    tf::check("Heading toMarkdown round-trip",
              doc.toMarkdown(),
              "### Title {#my-id}");
  }

  tf::summary();
  return tf::failed > 0 ? 1 : 0;
}
