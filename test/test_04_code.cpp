#include "test_framework.hpp"
#include "../lib/cppm.hpp"

/// 测试组 4：代码块和行内代码
int main() {
  std::cout << "=== Test 04: Code (Inline & Block) ===" << std::endl;

  // 基本行内代码
  {
    auto doc = cppm::Markdown::parse("Use `printf()` function.");
    tf::check("Basic inline code",
              doc.toHtml(),
              "<p>Use <code>printf()</code> function.</p>");
  }

  // 行内代码中的 HTML 转义
  {
    auto doc = cppm::Markdown::parse("Code: `<div>&amp;</div>`");
    tf::check("Inline code HTML escape",
              doc.toHtml(),
              "<p>Code: <code>&lt;div&gt;&amp;amp;&lt;/div&gt;</code></p>");
  }

  // 基本围栏代码块
  {
    auto doc = cppm::Markdown::parse("```\nhello\nworld\n```");
    tf::check("Basic code block",
              doc.toHtml(),
              "<pre><code>hello\nworld</code></pre>");
  }

  // 带语言标识的代码块
  {
    auto doc = cppm::Markdown::parse("```cpp\nint main() {\n  return 0;\n}\n```");
    tf::check("Code block with language",
              doc.toHtml(),
              "<pre><code class=\"language-cpp\">int main() {\n  return 0;\n}</code></pre>");
  }

  // 代码块中的 HTML 字符转义
  {
    auto doc = cppm::Markdown::parse("```html\n<div class=\"x\">&</div>\n```");
    tf::check("Code block HTML escape",
              doc.toHtml(),
              "<pre><code class=\"language-html\">&lt;div class=&quot;x&quot;&gt;&amp;&lt;/div&gt;</code></pre>");
  }

  // 代码块 toMarkdown 往返
  {
    auto doc = cppm::Markdown::parse("```python\nprint(\"hi\")\n```");
    tf::check("Code block round-trip",
              doc.toMarkdown(),
              "```python\nprint(\"hi\")\n```");
  }

  // 代码块后跟段落
  {
    auto doc = cppm::Markdown::parse("```\ncode\n```\n\nParagraph after.");
    tf::check("Code block followed by paragraph",
              doc.toHtml(),
              "<pre><code>code</code></pre><p>Paragraph after.</p>");
  }

  // 多个代码块
  {
    auto doc = cppm::Markdown::parse("```js\na();\n```\n\n```py\nb()\n```");
    tf::check("Multiple code blocks",
              doc.toHtml(),
              "<pre><code class=\"language-js\">a();</code></pre>"
              "<pre><code class=\"language-py\">b()</code></pre>");
  }

  tf::summary();
  return tf::failed > 0 ? 1 : 0;
}
