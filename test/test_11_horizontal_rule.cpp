#include "test_framework.hpp"
#include "../lib/cppm.hpp"

/// 测试组 11：水平分隔线
int main() {
  std::cout << "=== Test 11: Horizontal Rule ===" << std::endl;

  // --- 形式
  {
    auto doc = cppm::Markdown::parse("---");
    tf::check("HR with ---",
              doc.toHtml(),
              "<hr />");
  }

  // *** 形式
  {
    auto doc = cppm::Markdown::parse("***");
    tf::check("HR with ***",
              doc.toHtml(),
              "<hr />");
  }

  // ___ 形式
  {
    auto doc = cppm::Markdown::parse("___");
    tf::check("HR with ___",
              doc.toHtml(),
              "<hr />");
  }

  // 带空格
  {
    auto doc = cppm::Markdown::parse("- - -");
    tf::check("HR with spaces",
              doc.toHtml(),
              "<hr />");
  }

  // 段落之间的分隔线
  {
    auto doc = cppm::Markdown::parse("Above\n\n---\n\nBelow");
    tf::check("HR between paragraphs",
              doc.toHtml(),
              "<p>Above</p><hr /><p>Below</p>");
  }

  // 标题后跟分隔线
  {
    auto doc = cppm::Markdown::parse("# Title\n\n---\n\nContent");
    tf::check("Heading + HR + paragraph",
              doc.toHtml(),
              "<h1>Title</h1><hr /><p>Content</p>");
  }

  // toMarkdown 往返
  {
    auto doc = cppm::Markdown::parse("---");
    tf::check("HR round-trip",
              doc.toMarkdown(),
              "---");
  }

  tf::summary();
  return tf::failed > 0 ? 1 : 0;
}
