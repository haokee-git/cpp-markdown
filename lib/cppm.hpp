#pragma once

/**
 * @brief CPP-Markdown 总头文件
 *
 * 包含所有子头文件，使用时只需包含此文件即可。
 */

#include "markdown_item.hpp"
#include "markdown.hpp"
#include "parser.hpp"

// 块级元素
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
#include "math_block.hpp"

// 行内元素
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
