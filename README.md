# cpp-markdown

一个 C++14 的纯头文件 Markdown 解析库，命名空间为 `cppm`。将 Markdown 文本解析为 AST，可以渲染为 HTML 或序列化回 Markdown。

## 使用

只需包含一个头文件：

```cpp
#include "lib/cppm.hpp"
```

从字符串解析：

```cpp
auto doc = cppm::Markdown::parse("# Hello, **world**!");
std::string html = doc.toHtml();   // <h1>Hello, <strong>world</strong>!</h1>
std::string md   = doc.toMarkdown(); // # Hello, **world**!
```

从文件读取：

```cpp
auto doc = cppm::Markdown::open("document.md"); // 失败时抛出 std::runtime_error
```

### 数学公式

支持 KaTeX 和 MathJax，默认输出纯 HTML 标签：

```cpp
doc.setMathEngine(cppm::MathEngine::KaTeX);
std::string body    = doc.toHtml();
std::string scripts = doc.mathScripts(); // 插入 <head> 的 CDN 标签
```

## 支持的语法

**标准元素**：标题（1~6 级）、段落、引用块、有序/无序列表、代码块、表格、水平分隔线、超链接、图片、粗体、斜体、粗斜体、行内代码、硬换行、HTML 直传

**扩展语法**：删除线 `~~`、高亮 `==`、上标 `^`、下标 `~`、任务列表、定义列表、脚注、行内数学 `$`、块级数学 `$$`、Emoji shortcode、自动链接、自定义标题 ID `{#id}`、转义字符

## 文件结构

```
lib/
├── cppm.hpp          # 总入口，包含所有子头文件
├── markdown.hpp      # Markdown 文档类
├── parser.hpp        # 解析器（两阶段：块级 → 行内）
├── math_engine.hpp   # 数学引擎配置
└── ...               # 各元素头文件
cli/                  # 命令行工具（Rust + C++ FFI）
test/                 # 测试（15 组，覆盖各语法场景）
```

## 命令行工具

`cli/` 是一个 Rust 编写的命令行前端，调用 C++ 库将 `.md` 文件批量转换为 `.html`：

```
cppm file1.md file2.md ...
```

## 测试

```bash
cd test
bash run_all.sh
```

## 要求

- C++14 或更高版本
- 仅依赖标准库（Windows 下额外依赖 WinAPI 以处理 UTF-8 路径）

## 许可

[MIT License](LICENSE)
