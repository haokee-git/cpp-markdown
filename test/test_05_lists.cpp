#include "test_framework.hpp"
#include "../lib/cppm.hpp"

/// 测试组 5：列表（无序、有序、任务）
int main() {
  std::cout << "=== Test 05: Lists ===" << std::endl;

  // 基本无序列表
  {
    auto doc = cppm::Markdown::parse("- Apple\n- Banana\n- Cherry");
    tf::check("Basic unordered list",
              doc.toHtml(),
              "<ul><li><p>Apple</p></li><li><p>Banana</p></li><li><p>Cherry</p></li></ul>");
  }

  // 基本有序列表
  {
    auto doc = cppm::Markdown::parse("1. First\n2. Second\n3. Third");
    tf::check("Basic ordered list",
              doc.toHtml(),
              "<ol><li><p>First</p></li><li><p>Second</p></li><li><p>Third</p></li></ol>");
  }

  // 有序列表自定义起始编号
  {
    auto doc = cppm::Markdown::parse("5. Five\n6. Six");
    tf::check("Ordered list start=5",
              doc.toHtml(),
              "<ol start=\"5\"><li><p>Five</p></li><li><p>Six</p></li></ol>");
  }

  // 任务列表
  {
    auto doc = cppm::Markdown::parse("- [x] Done task\n- [ ] Open task\n- [X] Also done");
    tf::check("Task list",
              doc.toHtml(),
              "<ul>"
              "<li><input type=\"checkbox\" checked disabled /> Done task</li>"
              "<li><input type=\"checkbox\" disabled /> Open task</li>"
              "<li><input type=\"checkbox\" checked disabled /> Also done</li>"
              "</ul>");
  }

  // 列表项中包含粗体
  {
    auto doc = cppm::Markdown::parse("- **Bold item**\n- Normal item");
    tf::check("List item with bold",
              doc.toHtml(),
              "<ul><li><p><strong>Bold item</strong></p></li>"
              "<li><p>Normal item</p></li></ul>");
  }

  // 列表项中包含行内代码
  {
    auto doc = cppm::Markdown::parse("1. Use `vector`\n2. Use `map`");
    tf::check("Ordered list with inline code",
              doc.toHtml(),
              "<ol><li><p>Use <code>vector</code></p></li>"
              "<li><p>Use <code>map</code></p></li></ol>");
  }

  // 列表项中包含链接
  {
    auto doc = cppm::Markdown::parse("- [Google](https://google.com)\n- [GitHub](https://github.com)");
    tf::check("List items with links",
              doc.toHtml(),
              "<ul>"
              "<li><p><a href=\"https://google.com\">Google</a></p></li>"
              "<li><p><a href=\"https://github.com\">GitHub</a></p></li>"
              "</ul>");
  }

  // 任务列表项中包含行内格式
  {
    auto doc = cppm::Markdown::parse("- [x] **Important** task with `code`\n- [ ] *Optional* task");
    tf::check("Task list with inline formatting",
              doc.toHtml(),
              "<ul>"
              "<li><input type=\"checkbox\" checked disabled /> <strong>Important</strong> task with <code>code</code></li>"
              "<li><input type=\"checkbox\" disabled /> <em>Optional</em> task</li>"
              "</ul>");
  }

  // 列表项中包含数学公式
  {
    auto doc = cppm::Markdown::parse("- Formula: $x^2$\n- Another: $y=kx+b$");
    tf::check("List items with inline math",
              doc.toHtml(),
              "<ul>"
              "<li><p>Formula: <span class=\"math inline\">x^2</span></p></li>"
              "<li><p>Another: <span class=\"math inline\">y=kx+b</span></p></li>"
              "</ul>");
  }

  // 无序列表 toMarkdown 往返
  {
    auto doc = cppm::Markdown::parse("- A\n- B\n- C");
    tf::check("Unordered list round-trip",
              doc.toMarkdown(),
              "- A\n- B\n- C");
  }

  tf::summary();
  return tf::failed > 0 ? 1 : 0;
}
