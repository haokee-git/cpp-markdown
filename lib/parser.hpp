#pragma once

#include <algorithm>
#include <memory>
#include <regex>
#include <string>
#include <vector>

#include "markdown_item.hpp"
#include "heading.hpp"
#include "paragraph.hpp"
#include "blockquote.hpp"
#include "ordered_list.hpp"
#include "unordered_list.hpp"
#include "list_item.hpp"
#include "task_list.hpp"
#include "task_list_item.hpp"
#include "code_block.hpp"
#include "table.hpp"
#include "horizontal_rule.hpp"
#include "definition_list.hpp"
#include "definition_item.hpp"
#include "footnote.hpp"
#include "text.hpp"
#include "bold.hpp"
#include "italic.hpp"
#include "bold_italic.hpp"
#include "strikethrough.hpp"
#include "highlight.hpp"
#include "inline_code.hpp"
#include "link.hpp"
#include "image.hpp"
#include "line_break.hpp"
#include "auto_link.hpp"
#include "footnote_ref.hpp"
#include "emoji.hpp"
#include "subscript.hpp"
#include "superscript.hpp"
#include "escaped_char.hpp"
#include "html_inline.hpp"
#include "inline_math.hpp"
#include "math_block.hpp"

namespace cppm {

/**
 * @brief Markdown 文本解析器
 *
 * 负责将原始 Markdown 字符串转换为抽象语法树（AST）。
 * 采用两阶段解析：先解析块级元素，再解析行内元素。
 */
class Parser {
public:
  /**
   * @brief 将原始 Markdown 文本解析为块级元素列表
   * @param raw 原始 Markdown 文本
   * @return 块级元素列表
   */
  std::vector<std::shared_ptr<MarkdownItem>> parseBlocks(const std::string& raw) {
    std::vector<std::shared_ptr<MarkdownItem>> result;
    std::vector<std::string> lines = splitLines(raw);
    size_t i = 0;

    while (i < lines.size()) {
      // 跳过空行
      if (lines[i].empty() || isBlankLine(lines[i])) {
        ++i;
        continue;
      }

      // 行间数学公式块 $$...$$
      if (lines[i].size() >= 2 && lines[i].substr(0, 2) == "$$") {
        auto block = parseMathBlock(lines, i);
        if (block) {
          result.push_back(block);
        }
        continue;
      }

      // 围栏代码块
      if (lines[i].size() >= 3 && lines[i].substr(0, 3) == "```") {
        auto block = parseCodeBlock(lines, i);
        if (block) {
          result.push_back(block);
        }
        continue;
      }

      // 水平分隔线
      if (isHorizontalRule(lines[i])) {
        result.push_back(std::make_shared<HorizontalRule>());
        ++i;
        continue;
      }

      // 标题
      if (lines[i][0] == '#') {
        auto heading = parseHeading(lines[i]);
        if (heading) {
          result.push_back(heading);
          ++i;
          continue;
        }
      }

      // 引用块
      if (lines[i][0] == '>') {
        auto bq = parseBlockquote(lines, i);
        if (bq) {
          result.push_back(bq);
        }
        continue;
      }

      // 脚注定义
      if (lines[i].size() >= 4 && lines[i].substr(0, 2) == "[^") {
        auto fn = parseFootnote(lines[i]);
        if (fn) {
          result.push_back(fn);
          ++i;
          continue;
        }
      }

      // 任务列表（需在无序列表之前检测）
      if (isTaskListItem(lines[i])) {
        auto tl = parseTaskList(lines, i);
        if (tl) {
          result.push_back(tl);
        }
        continue;
      }

      // 无序列表
      if (isUnorderedListItem(lines[i])) {
        auto ul = parseUnorderedList(lines, i);
        if (ul) {
          result.push_back(ul);
        }
        continue;
      }

      // 有序列表
      if (isOrderedListItem(lines[i])) {
        auto ol = parseOrderedList(lines, i);
        if (ol) {
          result.push_back(ol);
        }
        continue;
      }

      // 表格（检查下一行是否为分隔行）
      if (i + 1 < lines.size() && isTableSeparator(lines[i + 1])) {
        auto table = parseTable(lines, i);
        if (table) {
          result.push_back(table);
        }
        continue;
      }

      // 定义列表（检查下一行是否以 `: ` 开头）
      if (i + 1 < lines.size() && lines[i + 1].size() >= 2 &&
          lines[i + 1][0] == ':' && lines[i + 1][1] == ' ') {
        auto dl = parseDefinitionList(lines, i);
        if (dl) {
          result.push_back(dl);
        }
        continue;
      }

      // 段落（默认）
      auto para = parseParagraph(lines, i);
      if (para) {
        result.push_back(para);
      }
    }

    return result;
  }

  /**
   * @brief 将文本片段解析为行内元素列表
   * @param text 文本片段
   * @return 行内元素列表
   */
  std::vector<std::shared_ptr<MarkdownItem>> parseInlines(const std::string& text) {
    std::vector<std::shared_ptr<MarkdownItem>> result;
    size_t i = 0;
    std::string pending;

    auto flushPending = [&]() {
      if (!pending.empty()) {
        result.push_back(std::make_shared<Text>(pending));
        pending.clear();
      }
    };

    while (i < text.size()) {
      // 转义字符
      if (text[i] == '\\' && i + 1 < text.size() && isEscapable(text[i + 1])) {
        flushPending();
        result.push_back(std::make_shared<EscapedChar>(text[i + 1]));
        i += 2;
        continue;
      }

      // 行内数学公式 $...$（不匹配 $$）
      if (text[i] == '$' && (i + 1 >= text.size() || text[i + 1] != '$')) {
        auto math = parseInlineMath(text, i);
        if (math) {
          flushPending();
          result.push_back(math);
          continue;
        }
      }

      // 行内 HTML 标签
      if (text[i] == '<' && i + 1 < text.size() &&
          (std::isalpha(text[i + 1]) || text[i + 1] == '/')) {
        size_t end = text.find('>', i);
        if (end != std::string::npos) {
          flushPending();
          result.push_back(std::make_shared<HtmlInline>(text.substr(i, end - i + 1)));
          i = end + 1;
          continue;
        }
      }

      // 行内代码
      if (text[i] == '`') {
        size_t end = text.find('`', i + 1);
        if (end != std::string::npos) {
          flushPending();
          result.push_back(std::make_shared<InlineCode>(text.substr(i + 1, end - i - 1)));
          i = end + 1;
          continue;
        }
      }

      // 图片
      if (text[i] == '!' && i + 1 < text.size() && text[i + 1] == '[') {
        auto img = parseImage(text, i);
        if (img) {
          flushPending();
          result.push_back(img);
          continue;
        }
      }

      // 链接
      if (text[i] == '[') {
        // 脚注引用
        if (i + 1 < text.size() && text[i + 1] == '^') {
          auto fnref = parseFootnoteRef(text, i);
          if (fnref) {
            flushPending();
            result.push_back(fnref);
            continue;
          }
        }
        auto link = parseLink(text, i);
        if (link) {
          flushPending();
          result.push_back(link);
          continue;
        }
      }

      // 粗斜体 ***
      if (text.substr(i, 3) == "***") {
        auto elem = parseBoldItalic(text, i);
        if (elem) {
          flushPending();
          result.push_back(elem);
          continue;
        }
      }

      // 粗体 **
      if (text.substr(i, 2) == "**") {
        auto elem = parseBold(text, i);
        if (elem) {
          flushPending();
          result.push_back(elem);
          continue;
        }
      }

      // 斜体 *
      if (text[i] == '*' && i + 1 < text.size() && text[i + 1] != ' ') {
        auto elem = parseItalic(text, i, '*');
        if (elem) {
          flushPending();
          result.push_back(elem);
          continue;
        }
      }

      // 删除线 ~~
      if (text.substr(i, 2) == "~~") {
        auto elem = parseDelimited(text, i, "~~", "~~");
        if (elem) {
          flushPending();
          auto s = std::make_shared<Strikethrough>();
          s->children_ = parseInlines(elem->content_);
          result.push_back(s);
          continue;
        }
      }

      // 高亮 ==
      if (text.substr(i, 2) == "==") {
        auto elem = parseDelimited(text, i, "==", "==");
        if (elem) {
          flushPending();
          auto h = std::make_shared<Highlight>();
          h->children_ = parseInlines(elem->content_);
          result.push_back(h);
          continue;
        }
      }

      // Emoji :shortcode:
      if (text[i] == ':') {
        auto emoji = parseEmoji(text, i);
        if (emoji) {
          flushPending();
          result.push_back(emoji);
          continue;
        }
      }

      // 上标 ^content^
      if (text[i] == '^') {
        auto elem = parseDelimited(text, i, "^", "^");
        if (elem) {
          flushPending();
          auto sup = std::make_shared<Superscript>();
          sup->children_ = parseInlines(elem->content_);
          result.push_back(sup);
          continue;
        }
      }

      // 下标 ~content~ （注意不要和 ~~ 冲突）
      if (text[i] == '~' && (i + 1 >= text.size() || text[i + 1] != '~')) {
        auto elem = parseDelimited(text, i, "~", "~");
        if (elem) {
          flushPending();
          auto sub = std::make_shared<Subscript>();
          sub->children_ = parseInlines(elem->content_);
          result.push_back(sub);
          continue;
        }
      }

      // 自动链接（裸 URL）
      if (text.substr(i, 8) == "https://" || text.substr(i, 7) == "http://") {
        auto al = parseAutoLink(text, i);
        if (al) {
          flushPending();
          result.push_back(al);
          continue;
        }
      }

      // 硬换行（行尾两个空格+换行）
      if (text[i] == ' ' && i + 1 < text.size() && text[i + 1] == ' ') {
        size_t j = i + 2;
        while (j < text.size() && text[j] == ' ') {
          ++j;
        }
        if (j < text.size() && text[j] == '\n') {
          flushPending();
          result.push_back(std::make_shared<LineBreak>());
          i = j + 1;
          continue;
        }
      }

      // 普通字符
      pending += text[i];
      ++i;
    }

    flushPending();
    return result;
  }

private:
  /**
   * @brief 用于解析分隔符包裹内容的辅助结构
   */
  struct DelimitedContent {
    std::string content_;
  };

  /**
   * @brief 将字符串按行分割
   * @param s 输入字符串
   * @return 行列表
   */
  static std::vector<std::string> splitLines(const std::string& s) {
    std::vector<std::string> lines;
    size_t pos = 0;
    while (pos < s.size()) {
      size_t end = s.find('\n', pos);
      if (end == std::string::npos) {
        lines.push_back(s.substr(pos));
        break;
      }
      std::string line = s.substr(pos, end - pos);
      // 去除行尾 \r
      if (!line.empty() && line.back() == '\r') {
        line.pop_back();
      }
      lines.push_back(line);
      pos = end + 1;
    }
    return lines;
  }

  /**
   * @brief 判断是否为空行
   * @param line 行文本
   * @return 是否为空行
   */
  static bool isBlankLine(const std::string& line) {
    for (char c : line) {
      if (c != ' ' && c != '\t') {
        return false;
      }
    }
    return true;
  }

  /**
   * @brief 判断是否为水平分隔线
   * @param line 行文本
   * @return 是否为水平分隔线
   */
  static bool isHorizontalRule(const std::string& line) {
    std::string trimmed;
    for (char c : line) {
      if (c != ' ') {
        trimmed += c;
      }
    }
    if (trimmed.size() < 3) {
      return false;
    }
    char ch = trimmed[0];
    if (ch != '-' && ch != '*' && ch != '_') {
      return false;
    }
    for (char c : trimmed) {
      if (c != ch) {
        return false;
      }
    }
    return true;
  }

  /**
   * @brief 判断是否为无序列表项
   * @param line 行文本
   * @return 是否为无序列表项
   */
  static bool isUnorderedListItem(const std::string& line) {
    size_t i = 0;
    while (i < line.size() && line[i] == ' ') {
      ++i;
    }
    return i < line.size() && (line[i] == '-' || line[i] == '*' || line[i] == '+') &&
           i + 1 < line.size() && line[i + 1] == ' ';
  }

  /**
   * @brief 判断是否为有序列表项
   * @param line 行文本
   * @return 是否为有序列表项
   */
  static bool isOrderedListItem(const std::string& line) {
    size_t i = 0;
    while (i < line.size() && line[i] == ' ') {
      ++i;
    }
    size_t start = i;
    while (i < line.size() && std::isdigit(line[i])) {
      ++i;
    }
    return i > start && i < line.size() && line[i] == '.' &&
           i + 1 < line.size() && line[i + 1] == ' ';
  }

  /**
   * @brief 判断是否为任务列表项
   * @param line 行文本
   * @return 是否为任务列表项
   */
  static bool isTaskListItem(const std::string& line) {
    size_t i = 0;
    while (i < line.size() && line[i] == ' ') {
      ++i;
    }
    if (i >= line.size() || (line[i] != '-' && line[i] != '*' && line[i] != '+')) {
      return false;
    }
    if (i + 1 >= line.size() || line[i + 1] != ' ') {
      return false;
    }
    std::string rest = line.substr(i + 2);
    return rest.size() >= 3 && rest[0] == '[' &&
           (rest[1] == ' ' || rest[1] == 'x' || rest[1] == 'X') &&
           rest[2] == ']';
  }

  /**
   * @brief 判断是否为表格分隔行
   * @param line 行文本
   * @return 是否为表格分隔行
   */
  static bool isTableSeparator(const std::string& line) {
    std::string trimmed = trim(line);
    if (trimmed.empty() || trimmed[0] != '|') {
      return false;
    }
    for (char c : trimmed) {
      if (c != '|' && c != '-' && c != ':' && c != ' ') {
        return false;
      }
    }
    return trimmed.find('-') != std::string::npos;
  }

  /**
   * @brief 判断字符是否可被转义
   * @param c 字符
   * @return 是否可被转义
   */
  static bool isEscapable(char c) {
    static const std::string escapable = "\\`*_{}[]()#+-.!~|^<>=:\"&$";
    return escapable.find(c) != std::string::npos;
  }

  /**
   * @brief 去除字符串首尾空白
   * @param s 输入字符串
   * @return 去除空白后的字符串
   */
  static std::string trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && (s[start] == ' ' || s[start] == '\t')) {
      ++start;
    }
    size_t end = s.size();
    while (end > start && (s[end - 1] == ' ' || s[end - 1] == '\t')) {
      --end;
    }
    return s.substr(start, end - start);
  }

  /**
   * @brief 解析标题
   * @param line 行文本
   * @return 标题元素，解析失败返回 nullptr
   */
  std::shared_ptr<Heading> parseHeading(const std::string& line) {
    int level = 0;
    size_t i = 0;
    while (i < line.size() && line[i] == '#') {
      ++level;
      ++i;
    }
    if (level < 1 || level > 6 || i >= line.size() || line[i] != ' ') {
      return nullptr;
    }
    std::string content = line.substr(i + 1);

    // 检查自定义 ID {#custom-id}
    std::string id;
    size_t idStart = content.rfind("{#");
    if (idStart != std::string::npos) {
      size_t idEnd = content.find('}', idStart);
      if (idEnd != std::string::npos && idEnd == content.size() - 1) {
        id = content.substr(idStart + 2, idEnd - idStart - 2);
        content = trim(content.substr(0, idStart));
      }
    }

    auto heading = std::make_shared<Heading>(level);
    heading->children_ = parseInlines(content);
    heading->id_ = id;
    return heading;
  }

  /**
   * @brief 解析引用块
   * @param lines 所有行
   * @param i 当前行索引，解析后会更新
   * @return 引用块元素
   */
  std::shared_ptr<Blockquote> parseBlockquote(const std::vector<std::string>& lines, size_t& i) {
    std::string inner;
    while (i < lines.size()) {
      if (lines[i].empty() || isBlankLine(lines[i])) {
        break;
      }
      if (lines[i][0] != '>') {
        break;
      }
      std::string line = lines[i].substr(1);
      if (!line.empty() && line[0] == ' ') {
        line = line.substr(1);
      }
      if (!inner.empty()) {
        inner += "\n";
      }
      inner += line;
      ++i;
    }
    auto bq = std::make_shared<Blockquote>();
    bq->children_ = parseBlocks(inner);
    return bq;
  }

  /**
   * @brief 解析围栏代码块
   * @param lines 所有行
   * @param i 当前行索引，解析后会更新
   * @return 代码块元素
   */
  std::shared_ptr<CodeBlock> parseCodeBlock(const std::vector<std::string>& lines, size_t& i) {
    std::string lang = lines[i].substr(3);
    lang = trim(lang);
    ++i;
    std::string code;
    while (i < lines.size()) {
      if (lines[i].size() >= 3 && lines[i].substr(0, 3) == "```") {
        ++i;
        break;
      }
      if (!code.empty()) {
        code += "\n";
      }
      code += lines[i];
      ++i;
    }
    auto block = std::make_shared<CodeBlock>();
    block->language_ = lang;
    block->code_ = code;
    return block;
  }

  /**
   * @brief 解析无序列表
   * @param lines 所有行
   * @param i 当前行索引，解析后会更新
   * @return 无序列表元素
   */
  std::shared_ptr<UnorderedList> parseUnorderedList(const std::vector<std::string>& lines, size_t& i) {
    auto ul = std::make_shared<UnorderedList>();
    while (i < lines.size() && isUnorderedListItem(lines[i])) {
      size_t j = 0;
      while (j < lines[i].size() && lines[i][j] == ' ') {
        ++j;
      }
      std::string content = lines[i].substr(j + 2);
      auto item = std::make_shared<ListItem>();
      // 收集续行（缩进的行）
      ++i;
      while (i < lines.size() && !lines[i].empty() && !isBlankLine(lines[i]) &&
             !isUnorderedListItem(lines[i]) && !isOrderedListItem(lines[i]) &&
             lines[i][0] == ' ') {
        content += "\n" + trim(lines[i]);
        ++i;
      }
      auto para = std::make_shared<Paragraph>();
      para->children_ = parseInlines(content);
      item->children_.push_back(para);
      ul->items_.push_back(item);
    }
    return ul;
  }

  /**
   * @brief 解析有序列表
   * @param lines 所有行
   * @param i 当前行索引，解析后会更新
   * @return 有序列表元素
   */
  std::shared_ptr<OrderedList> parseOrderedList(const std::vector<std::string>& lines, size_t& i) {
    auto ol = std::make_shared<OrderedList>();
    bool first = true;
    while (i < lines.size() && isOrderedListItem(lines[i])) {
      size_t j = 0;
      while (j < lines[i].size() && lines[i][j] == ' ') {
        ++j;
      }
      size_t numStart = j;
      while (j < lines[i].size() && std::isdigit(lines[i][j])) {
        ++j;
      }
      if (first) {
        ol->start_ = std::stoi(lines[i].substr(numStart, j - numStart));
        first = false;
      }
      std::string content = lines[i].substr(j + 2); // 跳过 ". "
      auto item = std::make_shared<ListItem>();
      ++i;
      while (i < lines.size() && !lines[i].empty() && !isBlankLine(lines[i]) &&
             !isOrderedListItem(lines[i]) && !isUnorderedListItem(lines[i]) &&
             lines[i][0] == ' ') {
        content += "\n" + trim(lines[i]);
        ++i;
      }
      auto para = std::make_shared<Paragraph>();
      para->children_ = parseInlines(content);
      item->children_.push_back(para);
      ol->items_.push_back(item);
    }
    return ol;
  }

  /**
   * @brief 解析任务列表
   * @param lines 所有行
   * @param i 当前行索引，解析后会更新
   * @return 任务列表元素
   */
  std::shared_ptr<TaskList> parseTaskList(const std::vector<std::string>& lines, size_t& i) {
    auto tl = std::make_shared<TaskList>();
    while (i < lines.size() && isTaskListItem(lines[i])) {
      size_t j = 0;
      while (j < lines[i].size() && lines[i][j] == ' ') {
        ++j;
      }
      std::string rest = lines[i].substr(j + 2); // 跳过 "- "
      bool checked = (rest[1] == 'x' || rest[1] == 'X');
      std::string content = rest.substr(3);
      if (!content.empty() && content[0] == ' ') {
        content = content.substr(1);
      }
      auto item = std::make_shared<TaskListItem>();
      item->checked_ = checked;
      item->children_ = parseInlines(content);
      tl->items_.push_back(item);
      ++i;
    }
    return tl;
  }

  /**
   * @brief 解析表格
   * @param lines 所有行
   * @param i 当前行索引，解析后会更新
   * @return 表格元素
   */
  std::shared_ptr<Table> parseTable(const std::vector<std::string>& lines, size_t& i) {
    auto table = std::make_shared<Table>();

    // 解析表头
    auto headerCells = splitTableRow(lines[i]);
    for (auto& cell : headerCells) {
      table->headers_.push_back(parseInlines(trim(cell)));
    }
    ++i;

    // 解析对齐行
    auto alignCells = splitTableRow(lines[i]);
    for (auto& cell : alignCells) {
      std::string trimmed = trim(cell);
      bool leftColon = !trimmed.empty() && trimmed[0] == ':';
      bool rightColon = !trimmed.empty() && trimmed.back() == ':';
      if (leftColon && rightColon) {
        table->alignments_.push_back(Table::Align::Center);
      } else if (rightColon) {
        table->alignments_.push_back(Table::Align::Right);
      } else if (leftColon) {
        table->alignments_.push_back(Table::Align::Left);
      } else {
        table->alignments_.push_back(Table::Align::None);
      }
    }
    ++i;

    // 解析数据行
    while (i < lines.size() && !lines[i].empty() && !isBlankLine(lines[i]) &&
           lines[i].find('|') != std::string::npos) {
      auto cells = splitTableRow(lines[i]);
      std::vector<std::vector<std::shared_ptr<MarkdownItem>>> row;
      for (auto& cell : cells) {
        row.push_back(parseInlines(trim(cell)));
      }
      table->rows_.push_back(row);
      ++i;
    }

    return table;
  }

  /**
   * @brief 分割表格行为单元格
   * @param line 行文本
   * @return 单元格文本列表
   */
  static std::vector<std::string> splitTableRow(const std::string& line) {
    std::vector<std::string> cells;
    std::string trimmed = trim(line);
    // 去除首尾的 |
    if (!trimmed.empty() && trimmed[0] == '|') {
      trimmed = trimmed.substr(1);
    }
    if (!trimmed.empty() && trimmed.back() == '|') {
      trimmed = trimmed.substr(0, trimmed.size() - 1);
    }
    size_t pos = 0;
    while (pos < trimmed.size()) {
      size_t end = trimmed.find('|', pos);
      if (end == std::string::npos) {
        cells.push_back(trimmed.substr(pos));
        break;
      }
      cells.push_back(trimmed.substr(pos, end - pos));
      pos = end + 1;
    }
    return cells;
  }

  /**
   * @brief 解析定义列表
   * @param lines 所有行
   * @param i 当前行索引，解析后会更新
   * @return 定义列表元素
   */
  std::shared_ptr<DefinitionList> parseDefinitionList(const std::vector<std::string>& lines, size_t& i) {
    auto dl = std::make_shared<DefinitionList>();
    while (i < lines.size()) {
      if (lines[i].empty() || isBlankLine(lines[i])) {
        break;
      }
      // 术语行
      auto item = std::make_shared<DefinitionItem>();
      item->term_ = parseInlines(lines[i]);
      ++i;
      // 定义行
      while (i < lines.size() && lines[i].size() >= 2 &&
             lines[i][0] == ':' && lines[i][1] == ' ') {
        item->definitions_.push_back(parseInlines(lines[i].substr(2)));
        ++i;
      }
      dl->items_.push_back(item);
    }
    return dl;
  }

  /**
   * @brief 解析脚注定义
   * @param line 行文本
   * @return 脚注元素
   */
  std::shared_ptr<Footnote> parseFootnote(const std::string& line) {
    size_t closeB = line.find("]:");
    if (closeB == std::string::npos || line[0] != '[' || line[1] != '^') {
      return nullptr;
    }
    std::string id = line.substr(2, closeB - 2);
    std::string content = trim(line.substr(closeB + 2));
    auto fn = std::make_shared<Footnote>(id);
    fn->children_ = parseInlines(content);
    return fn;
  }

  /**
   * @brief 解析段落
   * @param lines 所有行
   * @param i 当前行索引，解析后会更新
   * @return 段落元素
   */
  std::shared_ptr<Paragraph> parseParagraph(const std::vector<std::string>& lines, size_t& i) {
    std::string content;
    while (i < lines.size() && !lines[i].empty() && !isBlankLine(lines[i])) {
      // 遇到块级元素标记时停止
      if (lines[i][0] == '#' || lines[i][0] == '>' ||
          (lines[i].size() >= 3 && lines[i].substr(0, 3) == "```") ||
          isHorizontalRule(lines[i]) || isUnorderedListItem(lines[i]) ||
          isOrderedListItem(lines[i]) || isTaskListItem(lines[i])) {
        break;
      }
      // 表格检测
      if (i + 1 < lines.size() && isTableSeparator(lines[i + 1])) {
        break;
      }
      // 定义列表检测
      if (i + 1 < lines.size() && lines[i + 1].size() >= 2 &&
          lines[i + 1][0] == ':' && lines[i + 1][1] == ' ') {
        break;
      }
      if (!content.empty()) {
        content += "\n";
      }
      content += lines[i];
      ++i;
    }
    if (content.empty()) {
      ++i; // 防止无限循环
      return nullptr;
    }
    auto para = std::make_shared<Paragraph>();
    para->children_ = parseInlines(content);
    return para;
  }

  // ==================== 行内解析辅助方法 ====================

  /**
   * @brief 解析粗斜体（***content***）
   * @param text 文本
   * @param i 当前位置，解析后会更新
   * @return 粗斜体元素，解析失败返回 nullptr
   */
  std::shared_ptr<BoldItalic> parseBoldItalic(const std::string& text, size_t& i) {
    size_t end = text.find("***", i + 3);
    if (end == std::string::npos) {
      return nullptr;
    }
    std::string inner = text.substr(i + 3, end - i - 3);
    auto elem = std::make_shared<BoldItalic>();
    elem->children_ = parseInlines(inner);
    i = end + 3;
    return elem;
  }

  /**
   * @brief 解析粗体（**content**）
   * @param text 文本
   * @param i 当前位置，解析后会更新
   * @return 粗体元素，解析失败返回 nullptr
   */
  std::shared_ptr<Bold> parseBold(const std::string& text, size_t& i) {
    size_t end = text.find("**", i + 2);
    if (end == std::string::npos) {
      return nullptr;
    }
    std::string inner = text.substr(i + 2, end - i - 2);
    auto elem = std::make_shared<Bold>();
    elem->children_ = parseInlines(inner);
    i = end + 2;
    return elem;
  }

  /**
   * @brief 解析斜体（*content* 或 _content_）
   * @param text 文本
   * @param i 当前位置，解析后会更新
   * @param delim 分隔字符
   * @return 斜体元素，解析失败返回 nullptr
   */
  std::shared_ptr<Italic> parseItalic(const std::string& text, size_t& i, char delim) {
    size_t end = text.find(delim, i + 1);
    if (end == std::string::npos) {
      return nullptr;
    }
    std::string inner = text.substr(i + 1, end - i - 1);
    auto elem = std::make_shared<Italic>();
    elem->children_ = parseInlines(inner);
    i = end + 1;
    return elem;
  }

  /**
   * @brief 解析分隔符包裹的内容
   * @param text 文本
   * @param i 当前位置，解析后会更新
   * @param open 开始分隔符
   * @param close 结束分隔符
   * @return 解析结果，失败返回 nullptr
   */
  std::shared_ptr<DelimitedContent> parseDelimited(const std::string& text, size_t& i,
                                                    const std::string& open,
                                                    const std::string& close) {
    size_t end = text.find(close, i + open.size());
    if (end == std::string::npos) {
      return nullptr;
    }
    auto result = std::make_shared<DelimitedContent>();
    result->content_ = text.substr(i + open.size(), end - i - open.size());
    i = end + close.size();
    return result;
  }

  /**
   * @brief 解析链接
   * @param text 文本
   * @param i 当前位置，解析后会更新
   * @return 链接元素，解析失败返回 nullptr
   */
  std::shared_ptr<Link> parseLink(const std::string& text, size_t& i) {
    size_t closeB = text.find(']', i + 1);
    if (closeB == std::string::npos || closeB + 1 >= text.size() || text[closeB + 1] != '(') {
      return nullptr;
    }
    size_t closeP = text.find(')', closeB + 2);
    if (closeP == std::string::npos) {
      return nullptr;
    }
    std::string linkText = text.substr(i + 1, closeB - i - 1);
    std::string urlPart = text.substr(closeB + 2, closeP - closeB - 2);

    auto link = std::make_shared<Link>();
    link->children_ = parseInlines(linkText);

    // 解析 URL 和可选标题
    size_t quoteStart = urlPart.find('"');
    if (quoteStart != std::string::npos) {
      size_t quoteEnd = urlPart.find('"', quoteStart + 1);
      if (quoteEnd != std::string::npos) {
        link->url_ = trim(urlPart.substr(0, quoteStart));
        link->title_ = urlPart.substr(quoteStart + 1, quoteEnd - quoteStart - 1);
      } else {
        link->url_ = trim(urlPart);
      }
    } else {
      link->url_ = trim(urlPart);
    }

    i = closeP + 1;
    return link;
  }

  /**
   * @brief 解析图片
   * @param text 文本
   * @param i 当前位置，解析后会更新
   * @return 图片元素，解析失败返回 nullptr
   */
  std::shared_ptr<Image> parseImage(const std::string& text, size_t& i) {
    // ![alt](url "title")
    if (i + 1 >= text.size() || text[i + 1] != '[') {
      return nullptr;
    }
    size_t closeB = text.find(']', i + 2);
    if (closeB == std::string::npos || closeB + 1 >= text.size() || text[closeB + 1] != '(') {
      return nullptr;
    }
    size_t closeP = text.find(')', closeB + 2);
    if (closeP == std::string::npos) {
      return nullptr;
    }
    std::string alt = text.substr(i + 2, closeB - i - 2);
    std::string urlPart = text.substr(closeB + 2, closeP - closeB - 2);

    auto img = std::make_shared<Image>();
    img->alt_ = alt;

    size_t quoteStart = urlPart.find('"');
    if (quoteStart != std::string::npos) {
      size_t quoteEnd = urlPart.find('"', quoteStart + 1);
      if (quoteEnd != std::string::npos) {
        img->url_ = trim(urlPart.substr(0, quoteStart));
        img->title_ = urlPart.substr(quoteStart + 1, quoteEnd - quoteStart - 1);
      } else {
        img->url_ = trim(urlPart);
      }
    } else {
      img->url_ = trim(urlPart);
    }

    i = closeP + 1;
    return img;
  }

  /**
   * @brief 解析脚注引用
   * @param text 文本
   * @param i 当前位置，解析后会更新
   * @return 脚注引用元素，解析失败返回 nullptr
   */
  std::shared_ptr<FootnoteRef> parseFootnoteRef(const std::string& text, size_t& i) {
    // [^id]
    size_t closeB = text.find(']', i + 2);
    if (closeB == std::string::npos) {
      return nullptr;
    }
    // 确保不是脚注定义（[^id]:）
    if (closeB + 1 < text.size() && text[closeB + 1] == '(') {
      return nullptr;
    }
    std::string id = text.substr(i + 2, closeB - i - 2);
    if (id.empty()) {
      return nullptr;
    }
    i = closeB + 1;
    return std::make_shared<FootnoteRef>(id);
  }

  /**
   * @brief 解析 Emoji
   * @param text 文本
   * @param i 当前位置，解析后会更新
   * @return Emoji 元素，解析失败返回 nullptr
   */
  std::shared_ptr<Emoji> parseEmoji(const std::string& text, size_t& i) {
    size_t end = text.find(':', i + 1);
    if (end == std::string::npos || end == i + 1) {
      return nullptr;
    }
    std::string shortcode = text.substr(i + 1, end - i - 1);
    // shortcode 只包含字母数字和下划线、加减号
    for (char c : shortcode) {
      if (!std::isalnum(c) && c != '_' && c != '+' && c != '-') {
        return nullptr;
      }
    }
    i = end + 1;
    return std::make_shared<Emoji>(shortcode);
  }

  /**
   * @brief 解析自动链接（裸 URL）
   * @param text 文本
   * @param i 当前位置，解析后会更新
   * @return 自动链接元素，解析失败返回 nullptr
   */
  std::shared_ptr<AutoLink> parseAutoLink(const std::string& text, size_t& i) {
    size_t end = i;
    while (end < text.size() && text[end] != ' ' && text[end] != '\n' &&
           text[end] != '\t' && text[end] != ')' && text[end] != ']' &&
           text[end] != '>' && text[end] != '"') {
      ++end;
    }
    if (end == i) {
      return nullptr;
    }
    std::string url = text.substr(i, end - i);
    // 去除末尾标点
    while (!url.empty() && (url.back() == '.' || url.back() == ',' ||
           url.back() == ';' || url.back() == '!' || url.back() == '?')) {
      url.pop_back();
      --end;
    }
    i = end;
    return std::make_shared<AutoLink>(url);
  }

  /**
   * @brief 解析行间数学公式块（$$...$$）
   * @param lines 所有行
   * @param i 当前行索引，解析后会更新
   * @return 行间数学公式元素
   */
  std::shared_ptr<MathBlock> parseMathBlock(const std::vector<std::string>& lines, size_t& i) {
    std::string firstLine = lines[i].substr(2);
    firstLine = trim(firstLine);
    ++i;
    // 单行形式 $$ expr $$
    if (!firstLine.empty() && firstLine.size() >= 2 &&
        firstLine.substr(firstLine.size() - 2) == "$$") {
      std::string expr = firstLine.substr(0, firstLine.size() - 2);
      return std::make_shared<MathBlock>(trim(expr));
    }
    // 多行形式
    std::string expr;
    if (!firstLine.empty()) {
      expr = firstLine;
    }
    while (i < lines.size()) {
      if (lines[i].size() >= 2 && trim(lines[i]) == "$$") {
        ++i;
        break;
      }
      if (!expr.empty()) {
        expr += "\n";
      }
      expr += lines[i];
      ++i;
    }
    return std::make_shared<MathBlock>(expr);
  }

  /**
   * @brief 解析行内数学公式（$...$）
   * @param text 文本
   * @param i 当前位置，解析后会更新
   * @return 行内数学公式元素，解析失败返回 nullptr
   */
  std::shared_ptr<InlineMath> parseInlineMath(const std::string& text, size_t& i) {
    size_t end = text.find('$', i + 1);
    if (end == std::string::npos || end == i + 1) {
      return nullptr;
    }
    std::string expr = text.substr(i + 1, end - i - 1);
    i = end + 1;
    return std::make_shared<InlineMath>(expr);
  }
};

} // namespace cppm
