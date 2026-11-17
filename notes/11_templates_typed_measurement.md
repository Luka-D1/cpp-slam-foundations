# 11 模板与常用现代 C++ 类型机制

创建于 2026-11-17

程序为 `typed_measurement_demo`。骨架已建立，四个实验待完成。

学习路径是 **看课或听讲解 → 做笔记 → 填一个 TODO 并运行 → 用输出总结**。

## 一、同样的处理规则，两种数值类型

传感器前后两次计数是 100 和 107，差值是 7；两次残差读数是 1.50 m 和 2.75 m，差值是 1.25 m。两组数据都需要做减法，也都能用时间戳、数值和单位来表示。函数模板让减法规则可以复用，类模板让同一个观测结构可以分别保存整数或浮点数。

第 09 课用重载接收不同类型，第 10 课用自定义类型表达数值。现在先用一处定义处理两种数值，再核对编译器为这两次调用选择了什么类型。建议分两次，共约 3 小时。第一次做 TODO 1、2，第二次做 TODO 3、4。按路线图选看翁恺第 34、35 节，其余关键字直接结合下面的实验学习。

| 实验 | 先读问答 | 结果核对 |
|---|---|---|
| TODO 1 函数模板与推导 | 1～4 | 整数差值为 7，浮点差值为 1.25 |
| TODO 2 类模板与单位标签 | 5～7 | 能输出 `100 ms / 7 count` 和 `125 ms / 1.25 m` 对应的数据 |
| TODO 3 `auto` 与 `decltype` | 8～11 | 副本可改为 2.50，引用仍读到 1.25，四个类型检查通过 |
| TODO 4 `enum class` 与 `constexpr` | 12～15 | 1.25 m 换算为 125.00 cm，计数观测跳过换算 |

## 二、四个 TODO

代码位于 `exercises/11_typed_measurement/main.cpp`。单位枚举和打印单位名的函数已给出。四个实验可以独立完成，TODO 2 直接使用 TODO 1 的预期结果作为样例值。

### TODO 1 实现一个函数模板，处理两组减法

在 `demoFunctionTemplate` 上方定义 `template <typename T>` 开头的函数模板 `T difference(T current, T previous)`，返回当前读数减去前一读数。在实验中分别传入两项整数和两项浮点数。用 `auto` 保存并打印结果，预期是 7 和 1.25。

用已有头文件 `<type_traits>` 的 `std::is_same_v<类型一, 类型二>` 核对两个类型。例如，若你的整数结果叫 `count_delta`，就用 `static_assert(std::is_same_v<decltype(count_delta), int>);`。浮点结果同理，预期类型为 `double`。

两次都跑通后，可以临时加一行 `difference(107, 100.5)` 看诊断。找到 `T` 同时被推成 `int` 和 `double` 的提示，再验证 `difference<double>(107, 100.5)` 得到 6.5。恢复能编译的版本。

### TODO 2 用 `Measurement<T>` 保存观测

在 `demoClassTemplate` 上方定义 `template <typename T> struct Measurement`。提供三个公开成员，按顺序是 `int timestamp_ms`、`T value`、`Unit unit`。先用花括号初始化并打印两条记录。

| 类型 | 时间戳 | 数值 | 标签 |
|---|---:|---:|---|
| `Measurement<int>` | 100 ms | 7 | `Unit::Count` |
| `Measurement<double>` | 125 ms | 1.25 | `Unit::Meter` |

访问 `value` 时，分别检查它在两种类型里的含义。打印单位时调用已有的 `unitLabel`。这个结构用 `T` 决定数值的 C++ 类型，用 `unit` 记录单位。

### TODO 3 用一次修改看懂 `auto` 和引用

在 `demoTypeDeduction` 中，从 `stored_residual_m` 分别创建 `auto copy` 和 `const auto &view`。把 `copy` 改成 2.50，打印两个结果。预期 `copy` 为 2.50，`view` 仍读到原变量的 1.25。

用 `std::is_same_v` 和 `static_assert` 核对下表。前两个检查对应你刚声明的变量，后两个检查专门观察括号的影响。

| 表达式 | 类型 |
|---|---|
| `decltype(copy)` | `double` |
| `decltype(view)` | `const double &` |
| `decltype(stored_residual_m)` | `const double` |
| `decltype((stored_residual_m))` | `const double &` |

这里的只读引用可以联系第 02 课。运行后试着解释为什么给副本赋值不影响引用读到的值。

### TODO 4 只对米单位做换算，并在编译期校验规则

在 `demoEnumAndConstexpr` 上方定义 `constexpr double metersToCentimeters(double meters)`，将米乘以 100 得到厘米。在实验中用 `static_assert` 核对 `metersToCentimeters(1.25) == 125.0`。这组测试值和结果都能精确表示为 `double`。

用 `unit == Unit::Meter` 判断是否换算。米单位输入 1.25，应显示 **125.00 cm**。临时把 `unit` 改为 `Unit::Count` 重新运行，核对程序走跳过分支，再恢复样例。这个比较使用枚举标签，无需把标签转成整数。

## 三、面试问答

### 1. 函数模板解决什么问题？和重载是什么关系？

函数模板用类型参数复用一份实现。这里的两次调用分别用 `int` 和 `double` 实例化 `difference`。普通重载可以为不同参数使用各自的实现；函数模板也可以作为候选参与重载解析。

### 2. `typename T` 与 `class T` 这里有什么区别？

两种写法在声明普通类型模板参数时等价，`T` 可以是 `int`、`double` 或类类型。`class T` 在这个位置也可以接收内置类型。

### 3. 为什么 `difference(107, 100.5)` 会推导失败？

本课的两个形参都用同一个 `T`，第一个实参推导出 `int`，第二个推导出 `double`。编译器无法用一个 `T` 满足两次推导。显式写 `difference<double>(107, 100.5)` 后，`T` 已确定，第一个值可通过参数转换传入。 [C++17 草案的函数调用模板推导](https://timsong-cpp.github.io/cppwp/n4659/temp.deduct.call)

### 4. 怎样读模板报错？为什么模板定义常写在头文件里？

先找自己写的调用行和第一条具体诊断，判断是实参推导冲突，还是代入具体类型后函数体中的操作无效。例如 `difference` 需要所用类型支持减法，诊断里可能会直接指出找不到 `operator-`。编译器隐式实例化模板时一般需要看到定义，因此常把定义放在头文件里。

### 5. `Measurement<int>` 和 `Measurement<double>` 是同一个类型吗？

它们是同一个类模板产生的两个不同类型，各自的 `value` 成员分别为 `int` 和 `double`。模板值类型不同，不能直接把两个对象互相赋值。需要跨类型转换时，接口应明确转换规则。

### 6. `T` 和单位标签分别解决什么问题？

`T` 决定成员的数据类型，`Unit` 记录数据的含义。本课的普通枚举成员由调用者提供，因此 `Measurement<double>` 的对象可以带 `Unit::Meter`，也可以带其他标签。更严格的单位约束可以通过专门的类型设计表达。

### 7. `enum class` 和普通 `enum` 有什么区别？

`enum class` 的枚举项位于枚举自身的作用域内，例如 `Unit::Meter`，并且不会隐式转换成整数。这个例子让代码可以直接检查单位标签，避免把 `0` 或 `1` 当作业务含义。 [C++17 草案的枚举声明](https://timsong-cpp.github.io/cppwp/n4659/dcl.enum)

### 8. `auto` 什么时候会得到副本？

本课的 `auto copy = stored_residual_m` 推导出 `double`，创建独立变量，原变量的顶层 `const` 不会成为副本类型的一部分。若希望只读访问原对象，可明确写 `const auto &`。 [C++17 草案的 auto 推导](https://timsong-cpp.github.io/cppwp/n4659/dcl.spec.auto)

### 9. 对只读变量写 `auto &`，还能修改它吗？

引用会绑定到原变量。若原变量是 `const double`，`auto &` 会推导成 `const double &`。能否修改取决于最终类型。写 `const auto &` 则能明确表达只读意图，即使原变量本身可修改。

### 10. `decltype(x)` 和 `decltype((x))` 为什么可能不同？

对直接的变量名，`decltype(x)` 取变量的声明类型。加括号后，`decltype((x))` 按表达式规则处理，变量表达式是左值，因此结果带左值引用。本课原变量声明为 `const double`，两种写法分别得到 `const double` 和 `const double &`。 [C++17 草案的 decltype 规则](https://timsong-cpp.github.io/cppwp/n4659/dcl.type.simple)

### 11. 为什么用 `static_assert` 核对类型？

`std::is_same_v` 给出编译期布尔值，`static_assert` 要求它为真。检查错了会在编译时指出对应断言，检查通过时无需输出额外日志。将 `copy` 声明错成只读引用时，类型断言和赋值诊断都能帮助定位。

### 12. `unitLabel` 为什么还需要接收 `Unit`？

枚举值负责在代码中表达单位。打印时要把这个值转换为人能读懂的 `count` 或 `m`。返回文字的函数只用于显示，判断能否换算时直接比较枚举本身。

### 13. `const` 与 `constexpr` 有什么区别？

`const` 变量初始化后只能读，初值可以来自运行时。声明为 `constexpr` 的变量需要常量表达式初始化，也具有只读性。本课用 `constexpr` 函数表达可以在常量求值中使用的换算规则。 [C++17 草案的 constexpr 说明符](https://timsong-cpp.github.io/cppwp/n4659/dcl.constexpr)

### 14. `constexpr` 函数每次都会在编译期执行吗？

在本课的 `static_assert` 中，调用必须能在编译期求值。将来输入来自实际读取的日志时，仍可调用同一个函数做运行时换算。单凭控制台显示 125.00，无法判断编译器在什么时候完成了计算。

### 15. 这种写法对工程有什么用？

模板适合表达共用的计算或数据结构，具体类型仍然能在编译时检查。枚举标签适合表达单位、传感器种类或状态。实际阅读泛型接口时，可以先找模板实参和输入输出类型，再沿代码确认这两个类型支持的操作。

## 四、运行和收尾

所有命令都在 **WSL Ubuntu 的 `/home/luka/projects/cpp-slam-foundations`** 执行。

| 命令 | 用途 |
|---|---|
| `cd /home/luka/projects/cpp-slam-foundations` | 进入主开发仓库。 |
| `cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug` | 为新加入的第 11 课生成 Debug 构建配置。 |
| `cmake --build build --target typed_measurement_demo` | 单独编译第 11 课。 |
| `./build/exercises/11_typed_measurement/typed_measurement_demo` | 运行并核对当前已填完的实验。 |
| `clang-format --dry-run --Werror exercises/11_typed_measurement/main.cpp` | 检查代码格式。 |
| `git diff --check` | 检查已跟踪改动的空白。 |
| `git diff` | 阅读已跟踪文件的改动。 |
| `git status --short` | 核对文件状态。新增文件可打开确认，暂存后再检查差异。 |

| 实验 | 我的实际输出 | 我能口述的面试问题 |
|---|---|---|
| 1 函数模板 |  |  |
| 2 类模板 |  |  |
| 3 类型推导 |  |  |
| 4 枚举和常量求值 |  |  |

四个实验跑通后，能从代码指出 `T` 是怎么确定的、`auto` 何时得到副本、单位为何需要独立标签，以及哪条语句在编译期验证换算。记录自己实际遇到的诊断和输出，再按学习成果提交。
