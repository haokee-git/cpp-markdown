#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

#include "cppm.hpp"

#include <cstring>
#include <fstream>
#include <string>

extern "C" {

/**
 * @brief 将 Markdown 文件转换为 HTML 文件
 *
 * 读取 input_path 指定的 Markdown 文件，解析并渲染为完整 HTML 文档，
 * 写入 output_path。转换失败时将错误信息写入 error_buf。
 *
 * @param input_path   输入 Markdown 文件路径（C 字符串，UTF-8）
 * @param output_path  输出 HTML 文件路径（C 字符串，UTF-8）
 * @param error_buf    错误信息缓冲区
 * @param error_buf_size 缓冲区大小
 * @return 0 表示成功，-1 表示失败
 */
int cppm_md_to_html(const char* input_path,
                    const char* output_path,
                    char* error_buf,
                    int error_buf_size) {
  auto write_error = [&](const std::string& msg) {
    std::strncpy(error_buf, msg.c_str(), error_buf_size - 1);
    error_buf[error_buf_size - 1] = '\0';
  };

  try {
    cppm::Markdown doc = cppm::Markdown::open(input_path);

    std::string html =
        "<!DOCTYPE html>\n"
        "<html>\n"
        "<head>\n"
        "<meta charset=\"utf-8\" />\n"
        "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\" />\n"
        "</head>\n"
        "<body>\n";
    html += doc.toHtml();
    html += "</body>\n</html>\n";

    std::ofstream out;
#ifdef _WIN32
    // Windows 的 std::ofstream 不支持 UTF-8 std::string 路径，
    // 需先将 UTF-8 转换为 UTF-16 wchar_t* 再打开
    {
      int n = MultiByteToWideChar(CP_UTF8, 0, output_path, -1, nullptr, 0);
      wchar_t* wpath = new wchar_t[n];
      MultiByteToWideChar(CP_UTF8, 0, output_path, -1, wpath, n);
      out.open(wpath);
      delete[] wpath;
    }
#else
    out.open(output_path);
#endif
    if (!out.is_open()) {
      write_error(std::string("无法打开输出文件: ") + output_path);
      return -1;
    }

    out << html;
    if (!out) {
      write_error(std::string("写入文件失败: ") + output_path);
      return -1;
    }

    return 0;
  } catch (const std::exception& e) {
    write_error(e.what());
    return -1;
  } catch (...) {
    write_error("未知错误");
    return -1;
  }
}

} // extern "C"
