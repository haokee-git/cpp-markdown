#pragma once

namespace cppm {

/**
 * @brief 数学公式渲染引擎类型
 *
 * 控制数学公式在 HTML 输出中的渲染方式。
 * - None：使用纯 HTML 标签包裹（默认）
 * - KaTeX：使用 KaTeX 定界符，需配合 KaTeX 库使用
 * - MathJax：使用 MathJax 定界符，需配合 MathJax 库使用
 */
enum class MathEngine {
  None,
  KaTeX,
  MathJax
};

/**
 * @brief 数学渲染引擎的全局配置
 *
 * 使用静态方法存储当前的数学渲染引擎设置，
 * 供 InlineMath 和 MathBlock 在 toHtml() 中查询。
 */
struct MathConfig {
  /**
   * @brief 获取或设置当前数学渲染引擎
   * @return 当前引擎设置的引用
   */
  static MathEngine& engine() {
    static MathEngine e = MathEngine::None;
    return e;
  }
};

} // namespace cppm
