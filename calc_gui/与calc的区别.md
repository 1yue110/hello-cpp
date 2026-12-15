# calc_gui 与原本 calc 的区别

题目仍然是 A 题（十进制四则运算计算器，整数 + 复数，二叉链表表达式树），
文件形式与原 `calc`（参考 `src/calc/`、`hello-cpp/calc/`）一致（同样 14 个文件 + 本说明）。
不同点在于：**最终目标改为可交互的计算器界面（Win32 GUI）**，并遵循
A 题禁用 STL、不使用 `<memory>` 等少见头文件的要求。

## 文件对应关系

| 文件 | 原 calc | calc_gui |
|---|---|---|
| `console.h` | `setupConsole()` 设置控制台 UTF-8 | `utf8ToWide()` / `wideToUtf8()`，服务 GUI 文本转换（仍是唯一含 `windows.h` 的头） |
| `error.h` | 继承 `std::runtime_error` | 自带消息缓冲区、`what()`、`kind()`、`pos()`，不包含任何头文件 |
| `token.h` | `std::string text`；token 在 `calc` 命名空间 | `const char* text` + `textlen`（指向源串切片）；命名空间 `token`，函数 `isOpChar`/`tokenize` |
| `lexer.h/.cpp` | `Lexer(std::string_view)`、`std::vector<Token>` | `Lexer(const char*, int)`、`tokenize(Token* out, int max)`；无 STL |
| `number.h/.cpp` | `Number::parse(std::string_view)`；`std::string toString()` | `Number::parse(const char*, int)`；`int toString(char* out, int cap)`；命名空间 `Num` |
| `input.h/.cpp` | `std::string`/`std::vector<std::string>`；`fromConsole` | 手工输入交给界面输入框；`stripUtf8Bom`、`fromFile(path,lineNo,out,cap)`、`randomExpr(...,out,cap)` 都写调用方缓冲区 |
| `format.h/.cpp` | 返回 `std::string` | `reportError`/`resultLine` 写入调用方缓冲区并返回长度 |
| `expr_tree.h/.cpp` | `namespace calc`；`build`/`eval`/`postOrder`/`toInfix`/`toIndented`/`toDot` 返回 STL 类型 | `namespace MyTree`；节点字段 `leaf/value/op/lchild/rchild/index`；`BuildTree`/`Calcu`；文本输出写缓冲区；`postOrder(Node* out[], int cap)`；增加 `kMaxDepth = 200` 防界面粘贴深表达式爆栈 |
| `main.cpp` | 控制台 TODO 入口 | Win32 GUI：输入框、读取文件、随机、计算、清空、多行结果/树形显示区；异常在按钮回调统一 catch |

## 关键接口差异

1. **全面去 STL**：不出现 `<string>`、`<vector>`、`<string_view>`、`<fstream>`、`<iostream>`、`<memory>`、`<stdexcept>`。
   文本一律 `char* + int cap`，列表一律 `调用方数组 + int max`。
2. **错误处理**：继续用 `Errors::ParseError` / `Errors::EvalError`（均继承 `Errors::Error`），
   核心不打印、不退出；GUI 的按钮回调里 `catch (const Errors::Error&)` 后交给 `format::reportError` 显示。
3. **Token 是切片**：`text` 指向输入源，源缓冲区要在建树期间保持有效；
   数值解析必须用 `parse(text, textlen)`，不能当 C 字符串用。
4. **面向界面的树输出**：所有展示文本产出到调用方缓冲区；`toInfix(const Node*)` 保留，
   便于以后实现"点树上节点回填输入框"；`postOrder` 输出节点指针数组，避免解析字符串。
5. **无拷贝语义**：`ExprTree` 禁止拷贝、支持移动，`ExprTree t = ExprTree::BuildTree(tokens);` 可直接用。
6. **命名空间与现有草稿对齐**：`token`、`Num`、`Errors`、`MyTree`、`calc`；
   与 `hello-cpp/` 成品代码中重写后的 `token.h`、`number.h`、`error.h`、`expr_tree.h` 思路一致。

## 构建（Windows / MinGW g++）

在项目根目录下：

```bat
g++ -std=c++17 -O2 -Wall -Wextra -mwindows -Icalc_gui ^
    calc_gui\main.cpp calc_gui\lexer.cpp calc_gui\number.cpp ^
    calc_gui\input.cpp calc_gui\format.cpp calc_gui\expr_tree.cpp ^
    -o build\calc_gui.exe
```

当前所有核心函数仍是抛 `TODO` 的桩：程序能编译、窗口能打开，
点击计算/随机/读取会通过统一错误出口显示 "TODO(成员X)..."。
