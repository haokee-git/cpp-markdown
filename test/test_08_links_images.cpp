#include "test_framework.hpp"
#include "../lib/cppm.hpp"

/// 测试组 8：链接和图片
int main() {
  std::cout << "=== Test 08: Links & Images ===" << std::endl;

  // 基本链接
  {
    auto doc = cppm::Markdown::parse("[text](url)");
    tf::check("Basic link",
              doc.toHtml(),
              "<p><a href=\"url\">text</a></p>");
  }

  // 链接带标题
  {
    auto doc = cppm::Markdown::parse("[Google](https://google.com \"Search\")");
    tf::check("Link with title",
              doc.toHtml(),
              "<p><a href=\"https://google.com\" title=\"Search\">Google</a></p>");
  }

  // 链接文本中包含粗体
  {
    auto doc = cppm::Markdown::parse("[**bold link**](url)");
    tf::check("Link with bold text",
              doc.toHtml(),
              "<p><a href=\"url\"><strong>bold link</strong></a></p>");
  }

  // 链接文本中包含行内代码
  {
    auto doc = cppm::Markdown::parse("[`code`](url)");
    tf::check("Link with code text",
              doc.toHtml(),
              "<p><a href=\"url\"><code>code</code></a></p>");
  }

  // 基本图片
  {
    auto doc = cppm::Markdown::parse("![alt](image.png)");
    tf::check("Basic image",
              doc.toHtml(),
              "<p><img src=\"image.png\" alt=\"alt\" /></p>");
  }

  // 图片带标题
  {
    auto doc = cppm::Markdown::parse("![photo](pic.jpg \"My Photo\")");
    tf::check("Image with title",
              doc.toHtml(),
              "<p><img src=\"pic.jpg\" alt=\"photo\" title=\"My Photo\" /></p>");
  }

  // 自动链接
  {
    auto doc = cppm::Markdown::parse("Visit https://example.com for info.");
    tf::check("Auto link",
              doc.toHtml(),
              "<p>Visit <a href=\"https://example.com\">https://example.com</a> for info.</p>");
  }

  // 链接 toMarkdown 往返
  {
    auto doc = cppm::Markdown::parse("[text](url \"title\")");
    tf::check("Link round-trip",
              doc.toMarkdown(),
              "[text](url \"title\")");
  }

  // 图片 toMarkdown 往返
  {
    auto doc = cppm::Markdown::parse("![alt](url \"title\")");
    tf::check("Image round-trip",
              doc.toMarkdown(),
              "![alt](url \"title\")");
  }

  // 多个链接在同一段落
  {
    auto doc = cppm::Markdown::parse("[A](a) and [B](b) and [C](c)");
    tf::check("Multiple links in paragraph",
              doc.toHtml(),
              "<p><a href=\"a\">A</a> and <a href=\"b\">B</a> and <a href=\"c\">C</a></p>");
  }

  tf::summary();
  return tf::failed > 0 ? 1 : 0;
}
