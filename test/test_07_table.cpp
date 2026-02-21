#include "test_framework.hpp"
#include "../lib/cppm.hpp"

/// 测试组 7：表格
int main() {
  std::cout << "=== Test 07: Tables ===" << std::endl;

  // 基本表格
  {
    auto doc = cppm::Markdown::parse(
        "| A | B |\n"
        "| --- | --- |\n"
        "| 1 | 2 |");
    tf::check("Basic table",
              doc.toHtml(),
              "<table><thead><tr><th>A</th><th>B</th></tr></thead>"
              "<tbody><tr><td>1</td><td>2</td></tr></tbody></table>");
  }

  // 表格对齐
  {
    auto doc = cppm::Markdown::parse(
        "| Left | Center | Right |\n"
        "| :--- | :---: | ---: |\n"
        "| a | b | c |");
    tf::check("Table alignment",
              doc.toHtml(),
              "<table><thead><tr>"
              "<th style=\"text-align: left\">Left</th>"
              "<th style=\"text-align: center\">Center</th>"
              "<th style=\"text-align: right\">Right</th>"
              "</tr></thead><tbody><tr>"
              "<td style=\"text-align: left\">a</td>"
              "<td style=\"text-align: center\">b</td>"
              "<td style=\"text-align: right\">c</td>"
              "</tr></tbody></table>");
  }

  // 多行数据
  {
    auto doc = cppm::Markdown::parse(
        "| Name | Score |\n"
        "| --- | --- |\n"
        "| Alice | 95 |\n"
        "| Bob | 87 |\n"
        "| Carol | 92 |");
    tf::check("Table multiple rows",
              doc.toHtml(),
              "<table><thead><tr><th>Name</th><th>Score</th></tr></thead>"
              "<tbody>"
              "<tr><td>Alice</td><td>95</td></tr>"
              "<tr><td>Bob</td><td>87</td></tr>"
              "<tr><td>Carol</td><td>92</td></tr>"
              "</tbody></table>");
  }

  // 表格单元格包含粗体
  {
    auto doc = cppm::Markdown::parse(
        "| Header |\n"
        "| --- |\n"
        "| **bold cell** |");
    tf::check("Table cell with bold",
              doc.toHtml(),
              "<table><thead><tr><th>Header</th></tr></thead>"
              "<tbody><tr><td><strong>bold cell</strong></td></tr></tbody></table>");
  }

  // 表格单元格包含行内代码
  {
    auto doc = cppm::Markdown::parse(
        "| Function | Return |\n"
        "| --- | --- |\n"
        "| `main()` | `int` |");
    tf::check("Table cell with code",
              doc.toHtml(),
              "<table><thead><tr><th>Function</th><th>Return</th></tr></thead>"
              "<tbody><tr><td><code>main()</code></td><td><code>int</code></td></tr></tbody></table>");
  }

  // 表格单元格包含链接
  {
    auto doc = cppm::Markdown::parse(
        "| Site |\n"
        "| --- |\n"
        "| [Google](https://google.com) |");
    tf::check("Table cell with link",
              doc.toHtml(),
              "<table><thead><tr><th>Site</th></tr></thead>"
              "<tbody><tr><td><a href=\"https://google.com\">Google</a></td></tr></tbody></table>");
  }

  // 表格单元格包含数学公式
  {
    auto doc = cppm::Markdown::parse(
        "| Formula |\n"
        "| --- |\n"
        "| $x^2$ |");
    tf::check("Table cell with math",
              doc.toHtml(),
              "<table><thead><tr><th>Formula</th></tr></thead>"
              "<tbody><tr><td><span class=\"math inline\">x^2</span></td></tr></tbody></table>");
  }

  // 表格后跟段落
  {
    auto doc = cppm::Markdown::parse(
        "| A |\n"
        "| --- |\n"
        "| B |\n\n"
        "Paragraph after table.");
    tf::check("Table followed by paragraph",
              doc.toHtml(),
              "<table><thead><tr><th>A</th></tr></thead>"
              "<tbody><tr><td>B</td></tr></tbody></table>"
              "<p>Paragraph after table.</p>");
  }

  tf::summary();
  return tf::failed > 0 ? 1 : 0;
}
