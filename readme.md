# AI 编码规范 Skills

这个仓库用于维护个人 AI 编码规范，将约定整理成可复用的 Skill，让 AI 在不同项目中按照一致的命名、排版和代码组织方式编写、修改与审查代码。

目前包含一个 C/C++ 编码规范 Skill，主要面向嵌入式 Linux、单片机和 Qt 5.15 项目。仓库中的参考代码用于检查规则的实际效果，不是完整的业务工程。

## 目录结构

```text
SKILL/
├── readme.md
└── codeStyle/
    ├── SKILL.md                 # 编码规范正文及 Skill 元信息
    └── examples/
        ├── c_reference.h
        ├── c_reference.c        # C 参考代码
        ├── cpp_reference.h
        ├── cpp_reference.cpp    # C++ 参考代码
        ├── qt_reference.h
        └── qt_reference.cpp     # Qt 信号、槽及控件命名参考
```

## codeStyle 的作用

[规范正文](codeStyle/SKILL.md)定义了以下约定：

- 函数、变量、类、结构体、枚举、宏和文件的命名。
- 缩进、行长、大括号、空格、指针和引用的排版。
- 头文件引用顺序、分组及宏保护。
- 变量初始化、整数类型、宏定义及中文注释。
- Qt 信号、槽、控件及重写函数的命名。
- Qt 构造函数初始化列表只允许基类初始化，成员赋值和控件创建放在函数体内。
- 新增功能或同类函数前的分隔注释。

修改已有代码时，只整理新增和修改的部分，不扩大格式调整范围。实际编译器和 C++ 标准沿用目标项目配置。

## 如何使用

### 方式一：直接让 AI 读取规范

不安装 Skill 时，可以在能够读取本地文件的 AI 编码工具中，明确给出规范路径和开发任务。例如：

```text
请先读取 D:\Desk\SKILL\codeStyle\SKILL.md，按照其中的规则，
为当前项目新增 ADC 采样模块。只整理新增与修改的代码。
```

审查代码时也可以使用：

```text
请读取 D:\Desk\SKILL\codeStyle\SKILL.md，检查 adc_device.c 和 adc_device.h
是否符合规范。先列出问题和对应位置，不直接修改。
```

如果仓库在其他位置，请替换路径。使用不能读取本地文件的工具时，需要将规范正文提供给该工具。

### 方式二：安装为 Codex 本地 Skill

仓库目录名是 `codeStyle`，Skill 的名称由 `SKILL.md` 中的 `name` 字段定义，实际名称为 **embedded-c-cpp-style**。

可以将整个 `codeStyle` 文件夹复制到以下任一位置，并将复制后的文件夹命名为 `embedded-c-cpp-style`：

| 使用范围 | 安装目录 |
| --- | --- |
| 当前项目 | `<项目根目录>/.agents/skills/embedded-c-cpp-style/` |
| 当前用户的多个项目 | `~/.agents/skills/embedded-c-cpp-style/` |

确保安装后的路径中直接包含 `SKILL.md`，不要额外嵌套一层 `codeStyle`。

在 Codex CLI 或 IDE 扩展中，可以通过 `$` 选择 Skill，或在请求中明确引用：

```text
$embedded-c-cpp-style
为当前项目新增串口接收模块，按照这个 Skill 的编码规范实现。
```

如果新安装的 Skill 没有出现，可重启 Codex 后再检查。安装目录与调用方式参考 [Codex 官方 Skill 文档](https://learn.chatgpt.com/docs/build-skills)。

复制安装后，修改仓库内的规范需要同步到安装目录，才能保持规则一致。

## 如何检查与维护规则

先阅读 [C 参考代码](codeStyle/examples/c_reference.c)、[C++ 参考代码](codeStyle/examples/cpp_reference.cpp)
和 [Qt 参考代码](codeStyle/examples/qt_reference.cpp)，配套头文件展示类型声明、类声明和宏保护。

需要调整风格时，修改 `codeStyle/SKILL.md` 中的对应规则，并同步调整参考代码。规范正文是规则来源，示例用于展示规则效果。

普通 C/C++ 示例可以从仓库根目录执行以下语法检查：

```sh
gcc -std=c99 -Wall -Wextra -Werror -fsyntax-only codeStyle/examples/c_reference.c
g++ -std=c++11 -Wall -Wextra -Werror -fsyntax-only codeStyle/examples/cpp_reference.cpp
```

示例采用的编译标准不要求实际项目切换标准。Qt 示例需要在 Qt 5.15 Widgets 工程中启用 AUTOMOC 或使用 qmake，并加入 `cpp_reference.cpp`；示例未提供应用入口。
