这是一个 C++14 标准的库 CPP-Markdown，仅包含 .hpp 后缀的头文件，全部存放到 lib/ 当中。

代码规范参考 formatter.md，但需注意以下调整（库项目与竞赛代码的区别）：
- **禁止** `using namespace std;`，所有标准库符号必须加 `std::` 前缀
- 命名空间：所有代码包裹在 `namespace cppm` 中
- 类名采用大驼峰命名法（如 `MarkdownItem`、`CodeBlock`）
- 成员变量采用下划线后缀风格（如 `children_`、`level_`）
- 方法名采用小驼峰命名法（如 `toHtml()`、`toMarkdown()`）
- 头文件使用 `#pragma once` 作为头文件保护
- 使用 `std::shared_ptr<MarkdownItem>` 管理子元素的所有权

注释只写详细的中文 Doxygen，其余不写。

## 核心架构

### Markdown 类（lib/markdown.hpp）

整个 Markdown 文档的入口类。

- **成员变量**
  - `items_`：`std::vector<std::shared_ptr<MarkdownItem>>`，文档的顶层块级元素列表
  - `footnotes_`：`std::map<std::string, std::string>`，脚注 ID → 脚注内容的映射

- **静态工厂方法**
  - `parse(const std::string& raw)`：解析原始 Markdown 文本，返回 `Markdown` 对象
  - `open(const std::string& path)`：从文件路径读取 Markdown 文件内容并解析，返回 `Markdown` 对象。读取失败时抛出 `std::runtime_error`

- **成员函数**
  - `toMarkdown()`：将整个文档序列化为 Markdown 字符串
  - `toHtml()`：将整个文档渲染为 HTML 字符串。渲染前根据 `mathEngine_` 设置全局数学引擎配置，渲染完成后恢复原始设置
  - `setMathEngine(MathEngine engine)`：设置数学公式渲染引擎（`None`/`KaTeX`/`MathJax`）
  - `mathEngine()`：获取当前数学公式渲染引擎设置
  - `mathScripts()`：获取当前数学引擎所需的 HTML `<script>`/`<link>` 标签字符串，可插入到 HTML `<head>` 中。`None` 时返回空字符串

---

### MathEngine 枚举与 MathConfig（lib/math_engine.hpp）

数学公式渲染引擎的类型枚举与全局配置。

- **MathEngine 枚举值**
  - `None`：使用纯 HTML 标签包裹（默认）
  - `KaTeX`：使用 KaTeX 定界符 `\(...\)` / `\[...\]`，需配合 KaTeX 库使用
  - `MathJax`：使用 MathJax 定界符 `\(...\)` / `\[...\]`，需配合 MathJax 库使用

- **MathConfig**
  - `engine()`：静态方法，返回当前全局数学引擎设置的引用，供 `InlineMath` 和 `MathBlock` 在 `toHtml()` 中查询

---

### MarkdownItem 基类（lib/markdown_item.hpp）

所有 Markdown 元素的抽象基类。

- **纯虚成员函数**
  - `toMarkdown()`：以 Markdown 形式返回元素对应字符串
  - `toHtml()`：以 HTML 形式返回元素对应字符串

---

## 块级元素（Block-level Elements）

块级元素是文档的顶层结构单元，每个块级元素独占一个区域。

### Heading（lib/heading.hpp）

标题元素，支持 1~6 级。

- **成员变量**
  - `level_`：标题级别（1~6）
  - `children_`：行内元素列表
  - `id_`：可选的自定义标题 ID（扩展语法 `{#custom-id}`）
- **Markdown 输出**：`# 标题内容`（`#` 数量对应级别）
- **HTML 输出**：`<h1 id="custom-id">标题内容</h1>`

### Paragraph（lib/paragraph.hpp）

段落元素，内部包含多个行内元素。

- **成员变量**
  - `children_`：行内元素列表
- **Markdown 输出**：文本内容，段落间以空行分隔
- **HTML 输出**：`<p>内容</p>`

### Blockquote（lib/blockquote.hpp）

引用块，可嵌套，内部可包含任意块级元素。

- **成员变量**
  - `children_`：块级元素列表（支持嵌套引用、段落、列表等）
- **Markdown 输出**：每行前加 `> ` 前缀
- **HTML 输出**：`<blockquote>内容</blockquote>`

### OrderedList（lib/ordered_list.hpp）

有序列表。

- **成员变量**
  - `items_`：`std::vector<ListItem>` 列表项
  - `start_`：起始编号（默认为 1）
- **Markdown 输出**：`1. 内容`
- **HTML 输出**：`<ol start="1"><li>内容</li></ol>`

### UnorderedList（lib/unordered_list.hpp）

无序列表。

- **成员变量**
  - `items_`：`std::vector<ListItem>` 列表项
- **Markdown 输出**：`- 内容`
- **HTML 输出**：`<ul><li>内容</li></ul>`

### ListItem（lib/list_item.hpp）

列表项，内部可包含块级元素（支持嵌套列表）。

- **成员变量**
  - `children_`：块级元素列表

### TaskList（lib/task_list.hpp）

任务列表（扩展语法）。

- **成员变量**
  - `items_`：`std::vector<TaskListItem>` 任务项
- **Markdown 输出**：`- [x] 已完成` / `- [ ] 未完成`
- **HTML 输出**：带 `<input type="checkbox">` 的列表

### TaskListItem（lib/task_list_item.hpp）

任务列表项。

- **成员变量**
  - `checked_`：是否已勾选
  - `children_`：行内元素列表

### CodeBlock（lib/code_block.hpp）

围栏代码块（扩展语法），支持语言标识。

- **成员变量**
  - `language_`：语言标识（可为空）
  - `code_`：代码内容（纯文本，不解析行内元素）
- **Markdown 输出**：`` ```language\n代码\n``` ``
- **HTML 输出**：`<pre><code class="language-xxx">代码</code></pre>`

### Table（lib/table.hpp）

表格（扩展语法）。

- **成员变量**
  - `headers_`：表头行，每个单元格为行内元素列表
  - `alignments_`：每列的对齐方式（`left` / `center` / `right` / `none`）
  - `rows_`：数据行列表
- **Markdown 输出**：标准 Markdown 表格语法
- **HTML 输出**：`<table><thead>...</thead><tbody>...</tbody></table>`

### HorizontalRule（lib/horizontal_rule.hpp）

水平分隔线。

- **Markdown 输出**：`---`
- **HTML 输出**：`<hr />`

### DefinitionList（lib/definition_list.hpp）

定义列表（扩展语法）。

- **成员变量**
  - `items_`：`std::vector<DefinitionItem>` 定义项
- **HTML 输出**：`<dl><dt>术语</dt><dd>定义</dd></dl>`

### DefinitionItem（lib/definition_item.hpp）

定义列表项。

- **成员变量**
  - `term_`：术语（行内元素列表）
  - `definitions_`：定义内容列表，每条定义为行内元素列表

### Footnote（lib/footnote.hpp）

脚注定义（扩展语法）。渲染时收集到文档末尾统一输出。

- **成员变量**
  - `id_`：脚注标识符
  - `children_`：脚注内容（行内元素列表）

### MathBlock（lib/math_block.hpp）

行间数学公式（块级），使用 `$$` 包裹的 LaTeX 数学公式块。

- **成员变量**
  - `expr_`：LaTeX 数学表达式
- **Markdown 输出**：`$$\n表达式\n$$`
- **HTML 输出**
  - `None`：`<div class="math display">表达式</div>`（HTML 转义）
  - `KaTeX`/`MathJax`：`\[表达式\]`（原始 LaTeX）

---

## 行内元素（Inline Elements）

行内元素嵌套在块级元素内部，用于修饰文本。

### Text（lib/text.hpp）

纯文本元素，不包含任何格式化。

- **成员变量**
  - `content_`：文本内容
- **HTML 输出**：对 `<`、`>`、`&`、`"` 进行 HTML 转义后输出

### Bold（lib/bold.hpp）

粗体元素。

- **成员变量**
  - `children_`：行内元素列表
- **Markdown 输出**：`**内容**`
- **HTML 输出**：`<strong>内容</strong>`

### Italic（lib/italic.hpp）

斜体元素。

- **成员变量**
  - `children_`：行内元素列表
- **Markdown 输出**：`*内容*`
- **HTML 输出**：`<em>内容</em>`

### BoldItalic（lib/bold_italic.hpp）

粗斜体元素。

- **成员变量**
  - `children_`：行内元素列表
- **Markdown 输出**：`***内容***`
- **HTML 输出**：`<strong><em>内容</em></strong>`

### Strikethrough（lib/strikethrough.hpp）

删除线（扩展语法）。

- **成员变量**
  - `children_`：行内元素列表
- **Markdown 输出**：`~~内容~~`
- **HTML 输出**：`<del>内容</del>`

### Highlight（lib/highlight.hpp）

高亮（扩展语法）。

- **成员变量**
  - `children_`：行内元素列表
- **Markdown 输出**：`==内容==`
- **HTML 输出**：`<mark>内容</mark>`

### InlineMath（lib/inline_math.hpp）

行内数学公式，使用单个 `$` 包裹的 LaTeX 数学公式。

- **成员变量**
  - `expr_`：LaTeX 数学表达式
- **Markdown 输出**：`$表达式$`
- **HTML 输出**
  - `None`：`<span class="math inline">表达式</span>`（HTML 转义）
  - `KaTeX`/`MathJax`：`\(表达式\)`（原始 LaTeX）

### InlineCode（lib/inline_code.hpp）

行内代码。

- **成员变量**
  - `code_`：代码内容（纯文本）
- **Markdown 输出**：`` `代码` ``
- **HTML 输出**：`<code>代码</code>`

### Link（lib/link.hpp）

超链接。

- **成员变量**
  - `children_`：链接文本（行内元素列表）
  - `url_`：链接地址
  - `title_`：可选的链接标题
- **Markdown 输出**：`[文本](url "标题")`
- **HTML 输出**：`<a href="url" title="标题">文本</a>`

### Image（lib/image.hpp）

图片。

- **成员变量**
  - `alt_`：替代文本
  - `url_`：图片地址
  - `title_`：可选的图片标题
- **Markdown 输出**：`![替代文本](url "标题")`
- **HTML 输出**：`<img src="url" alt="替代文本" title="标题" />`

### LineBreak（lib/line_break.hpp）

硬换行（行尾两个空格或 `<br>`）。

- **Markdown 输出**：行尾两个空格 + 换行
- **HTML 输出**：`<br />`

### AutoLink（lib/auto_link.hpp）

自动链接（扩展语法），裸 URL 自动转为超链接。

- **成员变量**
  - `url_`：链接地址
- **Markdown 输出**：直接输出 URL
- **HTML 输出**：`<a href="url">url</a>`

### FootnoteRef（lib/footnote_ref.hpp）

脚注引用（扩展语法）。

- **成员变量**
  - `id_`：对应脚注的标识符
- **Markdown 输出**：`[^id]`
- **HTML 输出**：`<sup><a href="#fn-id">id</a></sup>`

### Emoji（lib/emoji.hpp）

Emoji 表情（扩展语法），支持 shortcode 形式。

- **成员变量**
  - `shortcode_`：Emoji 短代码（如 `joy`、`heart`）
- **Markdown 输出**：`:shortcode:`
- **HTML 输出**：对应的 Unicode Emoji 字符

### Subscript（lib/subscript.hpp）

下标（扩展语法）。

- **成员变量**
  - `children_`：行内元素列表
- **Markdown 输出**：`~内容~`
- **HTML 输出**：`<sub>内容</sub>`

### Superscript（lib/superscript.hpp）

上标（扩展语法）。

- **成员变量**
  - `children_`：行内元素列表
- **Markdown 输出**：`^内容^`
- **HTML 输出**：`<sup>内容</sup>`

### EscapedChar（lib/escaped_char.hpp）

转义字符，使用 `\` 转义的特殊字符。

- **成员变量**
  - `char_`：被转义的字符
- **Markdown 输出**：`\字符`
- **HTML 输出**：该字符本身（经 HTML 转义）

### HtmlInline（lib/html_inline.hpp）

内嵌的原始 HTML 标签，直接透传不做解析。

- **成员变量**
  - `html_`：原始 HTML 内容
- **Markdown 输出**：原样输出
- **HTML 输出**：原样输出

---

## 解析器（lib/parser.hpp）

Markdown 文本的解析器，负责将原始字符串转换为 AST。

- **解析流程**：两阶段解析
  1. **块级解析**：按空行和特殊前缀将文本分割为块级元素
  2. **行内解析**：对每个块级元素内部的文本进行行内元素解析

- **辅助函数**（作为 `Parser` 类的私有方法）
  - `parseBlocks()`：将原始文本解析为块级元素列表
  - `parseInlines()`：将文本片段解析为行内元素列表
  - `parseHeading()`：解析标题
  - `parseBlockquote()`：解析引用块
  - `parseList()`：解析列表（有序/无序/任务）
  - `parseCodeBlock()`：解析围栏代码块
  - `parseTable()`：解析表格
  - `parseHorizontalRule()`：解析水平分隔线
  - `parseDefinitionList()`：解析定义列表
  - `parseFootnote()`：解析脚注定义
  - `parseEmphasis()`：解析粗体/斜体/粗斜体
  - `parseLink()`：解析链接和图片
  - `parseInlineCode()`：解析行内代码
  - `parseMathBlock()`：解析行间数学公式块
  - `parseInlineMath()`：解析行内数学公式

---

## 文件结构

```
lib/
├── cppm.hpp               // 总头文件，包含所有子头文件
├── markdown.hpp           // Markdown 文档类
├── markdown_item.hpp      // MarkdownItem 基类
├── math_engine.hpp        // 数学渲染引擎枚举与配置
├── parser.hpp             // 解析器
│
├── heading.hpp            // 标题
├── paragraph.hpp          // 段落
├── blockquote.hpp         // 引用块
├── ordered_list.hpp       // 有序列表
├── unordered_list.hpp     // 无序列表
├── list_item.hpp          // 列表项
├── task_list.hpp          // 任务列表
├── task_list_item.hpp     // 任务列表项
├── code_block.hpp         // 围栏代码块
├── table.hpp              // 表格
├── horizontal_rule.hpp    // 水平分隔线
├── definition_list.hpp    // 定义列表
├── definition_item.hpp    // 定义列表项
├── footnote.hpp           // 脚注定义
├── math_block.hpp         // 行间数学公式
│
├── text.hpp               // 纯文本
├── bold.hpp               // 粗体
├── italic.hpp             // 斜体
├── bold_italic.hpp        // 粗斜体
├── strikethrough.hpp      // 删除线
├── highlight.hpp          // 高亮
├── inline_code.hpp        // 行内代码
├── inline_math.hpp        // 行内数学公式
├── link.hpp               // 超链接
├── image.hpp              // 图片
├── line_break.hpp         // 硬换行
├── auto_link.hpp          // 自动链接
├── footnote_ref.hpp       // 脚注引用
├── emoji.hpp              // Emoji
├── subscript.hpp          // 下标
├── superscript.hpp        // 上标
├── escaped_char.hpp       // 转义字符
└── html_inline.hpp        // 内嵌 HTML
```

## 测试

在 test/ 目录下存放并进行至少 10 组测试，涵盖各种情况和内容，确保最终项目无 Bug。
