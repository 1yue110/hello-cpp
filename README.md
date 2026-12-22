# 复数计算器（表达式二叉树）

一个支持**整数与复数**运算的控制台计算器，核心是表达式二叉树。
输入表达式后，程序依次完成：

1. **词法分析**：把表达式切成 Token（数值 / 运算符 / 括号）；
2. **建树**：用 Token 构造表达式二叉树（二叉链表）；
3. **求值**：后序遍历求值；
4. **输出**：结果、后序序列、树形结构。

## 环境要求

- C++17 编译器（g++ 或 MSVC）
- Windows 下推荐 TDM-GCC（自带 g++ 和 gdb）

## 编译与运行

在本目录（README 所在目录）执行：

```bash
g++ -std=c++17 -Wall -Wextra main.cpp lexer.cpp number.cpp input.cpp expr_tree.cpp -o calc_main.exe
```

运行：

```bash
calc_main.exe
```

> 注意：Windows 的 g++ 不会自己展开 `*.cpp`，请用上面写全文件名的命令；
> 在 Git Bash 里 `g++ *.cpp ...` 可以用，但 cmd / PowerShell 不行。

VSCode 用户：`Ctrl+Shift+B` 编译，`F5` 编译并调试（配置见 `.vscode/`）。

## 使用说明

菜单选项：

- `1` 手动输入：逐行输入表达式
- `2` 文件输入：输入文件路径，按行读取并求值
- `3` 随机输入：随机生成表达式
- `0` 退出

支持的运算：`+ - * / ^ %`、括号 `()`、一元负号 `-`；数值支持整数与复数（如 `4i`、`i`）。
除数为 0、语法错误等会统一捕获并给出错误定位（错误类型 + 出错位置 + `^` 指示）。

## 文件结构

| 文件 | 模块 | 负责人 | 说明 |
|---|---|---|---|
| main.cpp | 主程序 / 总装 | 成员 A | 菜单、三种输入、统一错误出口、结果显示 |
| expr_tree.cpp / .h | 表达式二叉树 | 成员 A | 建树、后序遍历求值、树形输出 |
| lexer.cpp / token.h | 词法分析 | 成员 B | 切分 Token（NUM / OP / 括号 / END） |
| number.cpp / .h | 数值类型 | 成员 C | 整数 / 复数的表示与四则运算、转字符串 |
| input.cpp / .h | 输入层 | — | 手动 / 文件 / 随机三种输入 |
| error.h | 错误定义 | — | Errors::Error / ParseError / EvalError |

## 说明

- `format.cpp`、`format.h` 目前为空（格式化逻辑已并入 `number.cpp` 的 `toString()`），可忽略。
- `calc/`、`calc_gui/` 是早期版本，与当前作业无关。
- 交作业只需提交上表的源文件，无需提交 `calc_main.exe` 和 `.vscode/`（后者含本机路径，换机器不适用）。
