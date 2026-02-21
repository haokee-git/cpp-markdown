#include "test_framework.hpp"
#include "../lib/cppm.hpp"

/// 测试组 15：完整文档测试（模拟真实 Markdown 文档）
int main() {
  std::cout << "=== Test 15: Full Document Simulation ===" << std::endl;

  // 完整文档：标题+段落+列表+代码块+表格+引用+分隔线+数学
  {
    std::string md =
        "# Project README\n\n"
        "This project implements a **Markdown parser** in `C++`.\n\n"
        "## Features\n\n"
        "- Parse *headings*\n"
        "- Parse **bold** and ~~strikethrough~~\n"
        "- Support $E=mc^2$ inline math\n\n"
        "## Example\n\n"
        "```cpp\nauto doc = Markdown::parse(text);\n```\n\n"
        "---\n\n"
        "## Data\n\n"
        "| Name | Value |\n"
        "| --- | --- |\n"
        "| x | 42 |\n\n"
        "> **Note:** This is important.\n\n"
        "$$\n\\int_0^1 f(x)\\,dx\n$$\n\n"
        "End of document.";

    auto doc = cppm::Markdown::parse(md);
    std::string html = doc.toHtml();

    tf::check("Full doc: starts with h1",
              html.find("<h1>Project README</h1>") == 0 ? "yes" : "no",
              "yes");

    // 包含关键内容
    tf::check("Full doc: contains strong",
              html.find("<strong>Markdown parser</strong>") != std::string::npos ? "yes" : "no",
              "yes");
    tf::check("Full doc: contains inline code",
              html.find("<code>C++</code>") != std::string::npos ? "yes" : "no",
              "yes");
    tf::check("Full doc: contains list",
              html.find("<ul>") != std::string::npos ? "yes" : "no",
              "yes");
    tf::check("Full doc: contains code block",
              html.find("<pre><code class=\"language-cpp\">") != std::string::npos ? "yes" : "no",
              "yes");
    tf::check("Full doc: contains hr",
              html.find("<hr />") != std::string::npos ? "yes" : "no",
              "yes");
    tf::check("Full doc: contains table",
              html.find("<table>") != std::string::npos ? "yes" : "no",
              "yes");
    tf::check("Full doc: contains blockquote",
              html.find("<blockquote>") != std::string::npos ? "yes" : "no",
              "yes");
    tf::check("Full doc: contains math block",
              html.find("<div class=\"math display\">") != std::string::npos ? "yes" : "no",
              "yes");
    tf::check("Full doc: contains inline math",
              html.find("<span class=\"math inline\">E=mc^2</span>") != std::string::npos ? "yes" : "no",
              "yes");
    tf::check("Full doc: contains strikethrough",
              html.find("<del>strikethrough</del>") != std::string::npos ? "yes" : "no",
              "yes");
    tf::check("Full doc: ends with paragraph",
              html.find("<p>End of document.</p>") != std::string::npos ? "yes" : "no",
              "yes");
  }

  // 空文档
  {
    auto doc = cppm::Markdown::parse("");
    tf::check("Empty document",
              doc.toHtml(),
              "");
    tf::check("Empty document markdown",
              doc.toMarkdown(),
              "");
  }

  // 只有空行的文档
  {
    auto doc = cppm::Markdown::parse("\n\n\n");
    tf::check("Whitespace-only document",
              doc.toHtml(),
              "");
  }

  // 纯文本文档（无任何格式化）
  {
    auto doc = cppm::Markdown::parse("Just plain text.\nAnother line.");
    tf::check("Plain text document",
              doc.toHtml(),
              "<p>Just plain text.\nAnother line.</p>");
  }

  // 文档末尾脚注
  {
    std::string md =
        "Text with footnote[^1].\n\n"
        "[^1]: The footnote content.";
    auto doc = cppm::Markdown::parse(md);
    tf::check("Document with footnotes: ref",
              doc.items_[0]->toHtml(),
              "<p>Text with footnote<sup><a href=\"#fn-1\">1</a></sup>.</p>");
    tf::check("Document with footnotes: def",
              doc.items_[1]->toHtml(),
              "<div id=\"fn-1\" class=\"footnote\"><p><sup>1</sup> The footnote content.</p></div>");
    tf::check("Document footnotes_ map populated",
              doc.footnotes_.count("1") ? "yes" : "no",
              "yes");
  }

  tf::summary();
  return tf::failed > 0 ? 1 : 0;
}
