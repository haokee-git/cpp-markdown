#pragma once

#include <memory>
#include <string>
#include <vector>
#include "markdown_item.hpp"

namespace cppm {

/**
 * @brief 表格元素（扩展语法）
 *
 * 支持表头、对齐方式和多行数据。
 */
class Table : public MarkdownItem {
public:
  /**
   * @brief 列对齐方式枚举
   */
  enum class Align { None, Left, Center, Right };

  std::string toMarkdown() const override {
    std::string result;
    // 表头行
    result += "|";
    for (auto& cell : headers_) {
      result += " ";
      for (auto& item : cell) {
        result += item->toMarkdown();
      }
      result += " |";
    }
    result += "\n";
    // 分隔行
    result += "|";
    for (size_t i = 0; i < headers_.size(); ++i) {
      Align align = i < alignments_.size() ? alignments_[i] : Align::None;
      switch (align) {
        case Align::Left: result += " :--- "; break;
        case Align::Center: result += " :---: "; break;
        case Align::Right: result += " ---: "; break;
        default: result += " --- "; break;
      }
      result += "|";
    }
    result += "\n";
    // 数据行
    for (size_t r = 0; r < rows_.size(); ++r) {
      result += "|";
      for (auto& cell : rows_[r]) {
        result += " ";
        for (auto& item : cell) {
          result += item->toMarkdown();
        }
        result += " |";
      }
      if (r + 1 < rows_.size()) {
        result += "\n";
      }
    }
    return result;
  }

  std::string toHtml() const override {
    std::string result = "<table><thead><tr>";
    for (size_t i = 0; i < headers_.size(); ++i) {
      result += "<th";
      if (i < alignments_.size() && alignments_[i] != Align::None) {
        result += " style=\"text-align: " + alignStr(alignments_[i]) + "\"";
      }
      result += ">";
      for (auto& item : headers_[i]) {
        result += item->toHtml();
      }
      result += "</th>";
    }
    result += "</tr></thead><tbody>";
    for (auto& row : rows_) {
      result += "<tr>";
      for (size_t i = 0; i < row.size(); ++i) {
        result += "<td";
        if (i < alignments_.size() && alignments_[i] != Align::None) {
          result += " style=\"text-align: " + alignStr(alignments_[i]) + "\"";
        }
        result += ">";
        for (auto& item : row[i]) {
          result += item->toHtml();
        }
        result += "</td>";
      }
      result += "</tr>";
    }
    result += "</tbody></table>";
    return result;
  }

  /** @brief 表头行，每个单元格为行内元素列表 */
  std::vector<std::vector<std::shared_ptr<MarkdownItem>>> headers_;
  /** @brief 每列的对齐方式 */
  std::vector<Align> alignments_;
  /** @brief 数据行列表 */
  std::vector<std::vector<std::vector<std::shared_ptr<MarkdownItem>>>> rows_;

private:
  static std::string alignStr(Align a) {
    switch (a) {
      case Align::Left: return "left";
      case Align::Center: return "center";
      case Align::Right: return "right";
      default: return "";
    }
  }
};

} // namespace cppm
