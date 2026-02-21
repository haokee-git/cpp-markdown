use colored::Colorize;
use std::env;
use std::ffi::{CStr, CString};
use std::io::Write;
use std::os::raw::{c_char, c_int};
use std::path::Path;

extern "C" {
    /// 将 Markdown 文件转换为 HTML 文件（由 C++ wrapper 提供）
    fn cppm_md_to_html(
        input_path: *const c_char,
        output_path: *const c_char,
        error_buf: *mut c_char,
        error_buf_size: c_int,
    ) -> c_int;
}

/// 调用 C++ 库将 Markdown 文件转换为 HTML，返回输出文件路径或错误信息
fn convert(input: &str) -> Result<String, String> {
    let output = Path::new(input)
        .with_extension("html")
        .to_string_lossy()
        .into_owned();

    let input_c = CString::new(input).map_err(|e| e.to_string())?;
    let output_c = CString::new(output.as_str()).map_err(|e| e.to_string())?;

    let mut error_buf = vec![0u8; 1024];

    let ret = unsafe {
        cppm_md_to_html(
            input_c.as_ptr(),
            output_c.as_ptr(),
            error_buf.as_mut_ptr() as *mut c_char,
            1024,
        )
    };

    if ret == 0 {
        Ok(output)
    } else {
        let err = unsafe { CStr::from_ptr(error_buf.as_ptr() as *const c_char) }
            .to_string_lossy()
            .into_owned();
        Err(err)
    }
}

/// 清除当前终端行（ANSI 转义码）
fn clear_line() {
    print!("\r\x1b[2K");
}

fn main() {
    // 在 Windows 上启用 ANSI 颜色支持
    #[cfg(windows)]
    colored::control::set_virtual_terminal(true).ok();

    let args: Vec<String> = env::args().skip(1).collect();

    if args.is_empty() {
        eprintln!(
            "{} {}",
            "用法:".yellow().bold(),
            "cppm [file1.md] [file2.md] ...".cyan()
        );
        std::process::exit(1);
    }

    let stdout = std::io::stdout();

    for arg in &args {
        let path = Path::new(arg);

        // 跳过非 .md 文件
        if path.extension().and_then(|e| e.to_str()) != Some("md") {
            println!(
                "{} {}  {}",
                "SKIP".yellow().bold(),
                arg.cyan(),
                "(非 .md 文件)".dimmed()
            );
            continue;
        }

        // 检查文件是否存在
        if !path.exists() {
            println!(
                "{} {}  {}",
                " ERR".red().bold(),
                arg.cyan(),
                "文件不存在".red()
            );
            continue;
        }

        // 打印"转换中"状态行
        print!(
            "{} {}  {}",
            " ...".dimmed().bold(),
            arg.cyan(),
            "转换中...".dimmed()
        );
        stdout.lock().flush().ok();

        // 执行转换
        match convert(arg) {
            Ok(output) => {
                clear_line();
                println!(
                    "{} {}  {} {}",
                    " OK ".green().bold(),
                    arg.cyan(),
                    "->".dimmed(),
                    output.green()
                );
            }
            Err(e) => {
                clear_line();
                println!(
                    "{} {}  {}",
                    " ERR".red().bold(),
                    arg.cyan(),
                    format!("错误: {}", e).red()
                );
            }
        }

        stdout.lock().flush().ok();
    }
}
