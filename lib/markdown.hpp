#pragma once

#include <fstream>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "markdown_item.hpp"
#include "math_engine.hpp"
#include "footnote.hpp"
#include "parser.hpp"

namespace cppm {

/**
 * @brief 整个 Markdown 文档的入口类
 *
 * 提供从原始文本或文件解析 Markdown 文档的能力，
 * 并支持序列化为 Markdown 字符串或渲染为 HTML 字符串。
 * 支持通过 setMathEngine() 设置数学公式渲染引擎（KaTeX/MathJax/无）。
 */
class Markdown {
public:
  /**
   * @brief 解析原始 Markdown 文本，返回 Markdown 对象
   * @param raw 原始 Markdown 文本
   * @return Markdown 文档对象
   */
  static Markdown parse(const std::string& raw) {
    Markdown doc;
    Parser parser;
    doc.items_ = parser.parseBlocks(raw);

    // 收集脚注定义
    for (auto& item : doc.items_) {
      auto fn = std::dynamic_pointer_cast<Footnote>(item);
      if (fn) {
        std::string content;
        for (auto& child : fn->children_) {
          content += child->toMarkdown();
        }
        doc.footnotes_[fn->id_] = content;
      }
    }

    return doc;
  }

  /**
   * @brief 从文件路径读取 Markdown 文件内容并解析
   * @param path 文件路径
   * @return Markdown 文档对象
   * @throws std::runtime_error 读取失败时抛出
   */
  static Markdown open(const std::string& path) {
    std::ifstream file;
#ifdef _WIN32
    // Windows 的 std::ifstream 不支持 UTF-8 std::string 路径，
    // 需先将 UTF-8 转换为 UTF-16 wstring
    {
      int wlen = MultiByteToWideChar(CP_UTF8, 0, path.c_str(), -1, nullptr, 0);
      std::wstring wpath(wlen, L'\0');
      MultiByteToWideChar(CP_UTF8, 0, path.c_str(), -1, &wpath[0], wlen);
      wpath.resize(wlen - 1);  // 去掉 MultiByteToWideChar 写入的末尾 null
      file.open(wpath.c_str());
    }
#else
    file.open(path);
#endif
    if (!file.is_open()) {
      throw std::runtime_error("Failed to open file: " + path);
    }
    std::string content((std::istreambuf_iterator<char>(file)),
                        std::istreambuf_iterator<char>());
    return parse(content);
  }

  /**
   * @brief 设置数学公式渲染引擎
   * @param engine 渲染引擎类型（None/KaTeX/MathJax）
   */
  void setMathEngine(MathEngine engine) {
    mathEngine_ = engine;
  }

  /**
   * @brief 获取当前数学公式渲染引擎设置
   * @return 当前渲染引擎类型
   */
  MathEngine mathEngine() const {
    return mathEngine_;
  }

  /**
   * @brief 获取当前数学引擎所需的 HTML 脚本/样式标签
   *
   * 返回引入 KaTeX 或 MathJax CDN 资源的 HTML 标签字符串，
   * 可直接插入到 HTML 文档的 `<head>` 中。
   * 当引擎为 None 时返回空字符串。
   * @return HTML 脚本/样式标签字符串
   */
  std::string mathScripts() const {
    switch (mathEngine_) {
      case MathEngine::KaTeX:
        return
          "<link rel=\"stylesheet\" href=\"https://cdn.jsdelivr.net/npm/katex@0.16/dist/katex.min.css\">\n"
          "<script src=\"https://cdn.jsdelivr.net/npm/katex@0.16/dist/katex.min.js\"></script>\n"
          "<script src=\"https://cdn.jsdelivr.net/npm/katex@0.16/dist/contrib/auto-render.min.js\"></script>\n"
          "<script>document.addEventListener(\"DOMContentLoaded\",function(){renderMathInElement(document.body,{delimiters:[{left:\"\\\\(\",right:\"\\\\)\",display:false},{left:\"\\\\[\",right:\"\\\\]\",display:true}]});});</script>";
      case MathEngine::MathJax:
        return
          "<script>MathJax={tex:{inlineMath:[[\"\\\\(\",\"\\\\)\"]],displayMath:[[\"\\\\[\",\"\\\\]\"]]}};</script>\n"
          "<script src=\"https://cdn.jsdelivr.net/npm/mathjax@3/es5/tex-mml-chtml.js\"></script>";
      default:
        return "";
    }
  }

  /**
   * @brief 将整个文档序列化为 Markdown 字符串
   * @return Markdown 格式的字符串
   */
  std::string toMarkdown() const {
    std::string result;
    for (size_t i = 0; i < items_.size(); ++i) {
      result += items_[i]->toMarkdown();
      if (i + 1 < items_.size()) {
        result += "\n\n";
      }
    }
    return result;
  }

  /**
   * @brief 将整个文档渲染为 HTML 字符串
   *
   * 根据 mathEngine_ 设置全局数学引擎配置，
   * 渲染完成后恢复原始设置。
   * @return HTML 格式的字符串
   */
  std::string toHtml() const {
    MathEngine prev = MathConfig::engine();
    MathConfig::engine() = mathEngine_;

    std::string result;
    for (auto& item : items_) {
      result += item->toHtml();
    }

    MathConfig::engine() = prev;
    return result;
  }

  /** @brief 文档的顶层块级元素列表 */
  std::vector<std::shared_ptr<MarkdownItem>> items_;
  /** @brief 脚注 ID → 脚注内容的映射 */
  std::map<std::string, std::string> footnotes_;

private:
  /** @brief 数学公式渲染引擎，默认为 None */
  MathEngine mathEngine_ = MathEngine::None;
};

} // namespace cppm
