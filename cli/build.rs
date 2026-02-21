use std::env;
use std::path::PathBuf;
use std::process::Command;

fn main() {
    let out_dir = PathBuf::from(env::var("OUT_DIR").unwrap());
    let manifest_dir = PathBuf::from(env::var("CARGO_MANIFEST_DIR").unwrap());
    let profile = env::var("PROFILE").unwrap();

    let lib_include = manifest_dir.parent().unwrap().join("lib");
    let wrapper_src = manifest_dir.join("cpp").join("wrapper.cpp");
    let dll_path = out_dir.join("cppm_wrapper.dll");
    let def_path = out_dir.join("cppm_wrapper.def");
    let lib_path = out_dir.join("cppm_wrapper.lib");

    // 1. 用 g++ 编译 C++ wrapper 为 DLL，静态链接 libstdc++ 和 libgcc
    let status = Command::new("g++")
        .args(&[
            "-shared",
            "-std=c++14",
            "-I",
            lib_include.to_str().unwrap(),
            wrapper_src.to_str().unwrap(),
            "-static-libstdc++",
            "-static-libgcc",
            "-o",
            dll_path.to_str().unwrap(),
        ])
        .status()
        .expect("无法运行 g++，请确认 g++ 已安装并在 PATH 中");

    if !status.success() {
        panic!("C++ wrapper DLL 编译失败");
    }

    // 2. 用 gendef 从 DLL 提取导出函数定义
    let status = Command::new("gendef")
        .arg(dll_path.to_str().unwrap())
        .current_dir(&out_dir)
        .status()
        .expect("无法运行 gendef");

    if !status.success() {
        panic!("gendef 失败，无法生成 .def 文件");
    }

    // 3. 用 MSVC 的 lib.exe 从 .def 生成 MSVC 格式导入库 (.lib)
    let lib_exe = PathBuf::from(
        r"d:\Program Files\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC\14.39.33519\bin\HostX64\x64\lib.exe",
    );

    let def_flag = format!("/DEF:{}", def_path.display());
    let out_flag = format!("/OUT:{}", lib_path.display());

    let status = Command::new(&lib_exe)
        .args(&["/NOLOGO", "/MACHINE:X64", &def_flag, &out_flag])
        .status()
        .expect("无法运行 lib.exe");

    if !status.success() {
        panic!("lib.exe 生成导入库失败");
    }

    // 4. 将 DLL 复制到最终可执行文件目录，运行时需要
    let exe_dir = manifest_dir.join("target").join(&profile);
    if exe_dir.exists() {
        let dst = exe_dir.join("cppm_wrapper.dll");
        std::fs::copy(&dll_path, &dst)
            .unwrap_or_else(|e| panic!("复制 DLL 失败: {}", e));
    }
    // 也尝试复制到 deps 子目录（cargo run 时查找路径）
    let deps_dir = exe_dir.join("deps");
    if deps_dir.exists() {
        std::fs::copy(&dll_path, deps_dir.join("cppm_wrapper.dll")).ok();
    }

    // 5. 告知 cargo 链接信息
    println!("cargo:rustc-link-search={}", out_dir.display());
    println!("cargo:rustc-link-lib=cppm_wrapper");
    println!("cargo:rerun-if-changed=cpp/wrapper.cpp");
    println!("cargo:rerun-if-changed=../lib");
}
