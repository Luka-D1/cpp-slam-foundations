# 12 异常与显式错误处理

创建于 2026-12-02

程序为 `measurement_validation_demo`，使用 C++17。建议安排约 2 小时，按 **看课或听讲解 → 做笔记 → 填一个 TODO 并运行 → 用输出总结** 的顺序学习。按路线图选看翁恺 C++ 第 36～38 节，再用实验补上 `std::optional` 和 `std::variant`。

## 一、坏一行 IMU 数据，整批还能继续吗？

假设上游已经把 IMU 日志拆成行号、毫秒时间戳和加速度数据列。逐行接收时，坏行可以跳过，后面的观测仍有用。如果本次请求的批大小填成 0，则无法按该配置启动处理，应拒绝这次配置更新。到第 13 课读日志时，可以把同样的逐行校验用在解析结果上。

本课规定时间戳 **大于等于 0**，时间戳后须有 **恰好 3 个**加速度数据列，单位为 m/s²。两项同时出错时先报告时间戳。各行独立校验，`0 ms` 是合法的起点。时间顺序和浮点数取值范围留给有相应需求的上游或下游逻辑。

| 样例行号 | 时间戳（ms） | 数据列数 | TODO 1、3 的预期状态 |
|---:|---:|---:|---|
| 2 | 100 | 3 | `ok` |
| 3 | -1 | 3 | `invalid timestamp` |
| 4 | 110 | 2 | `wrong column count` |
| 5 | -2 | 4 | `invalid timestamp` |
| 6 | 0 | 3 | `ok` |
| 7 | 120 | 4 | `wrong column count` |

| 实验 | 推荐先读 | 运行时核对 |
|---|---|---|
| 1 返回状态 | 问答 1～3 | 通过 2 行、拒绝 4 行 |
| 2 `optional` | 问答 4～6 | 有值 2 次，空结果 4 次 |
| 3 `variant` | 问答 7～9 | 成功时有三轴数据，失败时有行号和原因 |
| 4 异常与异常安全 | 问答 10～14 | 先看到析构，再看到捕获；批大小仍是 4 |

## 二、四个 TODO

打开 [main.cpp](../exercises/12_measurement_validation/main.cpp)。样例、类型和打印工具已给出。先做 TODO 1，再逐步复用到 TODO 2、3；TODO 4 可以单独练习。完成每个实验时删去对应的“待完成”提示。

### TODO 1 用返回状态区分坏时间戳与坏列数

1. 在 `demoReturnStatus` 上方实现 `ValidationStatus validateStatus(const RawMeasurement &row)`。先看 `timestamp_ms`，再用 `columns.size()` 与 `kExpectedColumns` 比较。按样例表返回三个枚举值之一。
2. 在已有循环里调用校验函数，用 `statusLabel` 打印状态。统计通过和拒绝的行数。调用者遇到单行错误时继续遍历。
3. 核对第 5 行只报告时间戳错误，第 6 行正常通过，第 7 行因列数过多被拒绝。最后得到 `accepted=2, rejected=4`。

### TODO 2 用 `optional` 表达有值或无值

1. 在 `demoOptional` 上方实现 `ValidMeasurement makeMeasurement(const RawMeasurement &row)`。调用此函数的前提是校验通过。把时间戳和三轴数据拷贝进定长结构，轴顺序为 X、Y、Z。
2. 实现 `std::optional<ValidMeasurement> tryMeasurement(const RawMeasurement &row)`。先调用 `validateStatus`。失败时返回 `std::nullopt`，通过时返回 `makeMeasurement` 生成的值。
3. 在 `demoOptional` 中遍历六行。用 `has_value()` 或 `if (result)` 检查，之后才解引用并调用 `printMeasurement`。对空结果打印行号和 `no valid measurement`。

两条成功观测按输入顺序出现。

```text
timestamp=100 ms, a=(0.10, 0.20, 9.80) m/s^2
timestamp=0 ms, a=(0.00, -0.25, 9.81) m/s^2
```

### TODO 3 用 `variant` 把值或失败原因带回去

1. 在 `demoVariant` 上方实现 `ValidationResult validateMeasurement(const RawMeasurement &row)`。这个别名表示 `std::variant<ValidMeasurement, ValidationError>`。调用 `validateStatus` 一次。成功时返回 `makeMeasurement` 的结果，失败时返回含有状态和行号的 `ValidationError`。
2. 在 `demoVariant` 中逐行调用。用 `std::get_if<ValidMeasurement>(&result)` 检查成功结果，有值时调用打印函数。再用 `std::get_if<ValidationError>(&result)` 取得错误，打印行号和 `statusLabel`。两个指针都在本次循环中使用。
3. 核对两条成功观测与 TODO 2 相同，拒绝记录各自能定位到源行。

```text
line 3: invalid timestamp
line 4: wrong column count
line 5: invalid timestamp
line 7: wrong column count
```

### TODO 4 用异常拒绝本次配置更新

1. 在 `demoExceptions` 上方实现 `void requireValidBatchSize(int batch_size)`。当 `batch_size <= 0` 时抛出 `std::runtime_error("batch size must be positive")`。正数正常返回。
2. 把 `active_batch_size` 改成可修改的变量，初始值为 2。在每次循环的 `try` 内创建 `ScopeTrace`，名称用 `"batch config"`。调用校验，通过后再赋值给 `active_batch_size`。
3. 用 `catch (const std::runtime_error &error)` 捕获，打印 `caught: ` 和 `error.what()`。在 `try/catch` 之后打印当前批大小。

第一次请求用 4 更新成功。第二次请求 0 时，校验抛出异常，赋值语句被跳过。将校验与赋值互换，观察当前批大小为何变成 0，然后恢复为先校验再赋值。

```text
initial active size=2
requested size=4
enter batch config
leave batch config
active size=4
requested size=0
enter batch config
leave batch config
caught: batch size must be positive
active size=4
```

## 三、面试问答

### 1. 怎样区分可恢复的输入错误、程序逻辑错误和运行异常？

先看当前层能采取什么行动。单行列数错误是预期会遇到的输入错误，调用者可记录后继续。校验失败后仍去读第三列是程序逻辑错误，应修复控制流，内部约束可用断言帮助定位。启动时依赖的资源不可用，或本次配置根本无法应用，可以将失败传给能决定重试、恢复旧状态或终止操作的上层。错误类型与传递机制都是接口设计的一部分。 [C++ Core Guidelines 错误处理](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#Re-exceptions)

### 2. 为什么用 `enum class` 返回状态？什么时候 `bool` 就够了？

调用者只关心通过与否时，`bool` 足够。若失败有多种原因，枚举能用 `InvalidTimestamp` 或 `WrongColumnCount` 表达原因，调用者也能用 `switch` 统计各类错误。这延续了第 11 课用类型标签表达状态的做法。

### 3. 单行校验为什么返回第一个错误？

接口约定决定优先级。本课先查时间戳，所以第 5 行结果稳定为 `InvalidTimestamp`。如果上游要一次修复该行的所有字段，可以把返回类型改成错误列表。单个状态适用于调用者只需要知道首个拒绝原因的场景。

### 4. `std::optional<T>` 适合什么接口？

它表达有一个 `T` 或没有值，适合查找、筛选等允许缺失的接口。`std::nullopt` 表示无值。这里 `optional` 为空时仅能知道观测被拒绝，需要统计原因时要增加错误信息。

### 5. `if (opt)`、`*opt` 和 `opt.value()` 有什么区别？

`if (opt)` 和 `has_value()` 都检查是否有值。`*opt` 和 `opt->member` 要求已经有值，C++17 中对空的 `optional` 使用它们属于未定义行为。`value()` 在空时抛出 `std::bad_optional_access`。 [C++17 草案的 optional 访问接口](https://timsong-cpp.github.io/cppwp/n4659/optional.observe)

### 6. 为什么不用 `0` 当无效时间戳？`value_or` 何时合适？

本课的 `0 ms` 是合法时间戳，当作哨兵会把第 6 行误判。`value_or(default_value)` 适合业务允许用默认值的场景，例如缺少一个可选展示参数。坏观测若被填成默认数据，后续统计可能把它当成真实采样。

### 7. `std::variant<T, E>` 为什么能保留拒绝原因？

它在正常有值时持有候选类型中的一个值，并记录当前是哪一种。本课的备选类型是 `ValidMeasurement` 和 `ValidationError`。前者装三轴数据，后者装错误状态和行号。

### 8. `std::get_if`、`std::get` 和 `std::visit` 怎么选？

`get_if<T>(&result)` 在当前类型匹配时返回指针，否则返回空指针。若已经知道当前类型，可以用 `get<T>(result)` 取引用，取错会抛 `std::bad_variant_access`。`visit` 适合给各候选类型统一分派处理函数，访问器要能处理所有候选类型。本课用 `get_if` 就能直接观察两个分支。 [C++17 草案的 variant 取值](https://timsong-cpp.github.io/cppwp/n4659/variant.get) · [variant 访问器](https://timsong-cpp.github.io/cppwp/n4659/variant.visit)

### 9. `variant` 会没有当前值吗？

在某些改变备选类型的赋值或 `emplace` 操作中，新值的构造若抛出异常，容器可能进入 `valueless_by_exception()` 状态。本课直接构造并返回简单的观测或错误对象，只需要处理正常的两个分支。 [C++17 草案的 variant 状态](https://timsong-cpp.github.io/cppwp/n4659/variant.status)

### 10. `throw`、`try` 和 `catch` 各自做什么？

`throw` 抛出异常，控制流向外寻找匹配的处理器。`try` 把需要处理异常的调用圈在一个范围内，`catch` 在匹配时接管控制流。程序可以先按具体类型捕获，随后再放标准异常基类。`catch (const std::exception &e)` 可以接住其公开派生异常并读取 `what()`。按 `const&` 捕获可以避免复制和基类按值捕获造成的切片。 [C++17 草案的异常处理器](https://timsong-cpp.github.io/cppwp/n4659/except.handle)

### 11. 栈展开时发生了什么？RAII 在这里有什么用？

控制流离开当前作用域向匹配的 `catch` 转移时，已经完成构造的局部对象会按构造完成顺序的逆序析构。实验中的 `leave batch config` 先于 `caught`，说明异常进入处理器前，`ScopeTrace` 已析构。第 04 课的 RAII 同样依靠析构释放文件、内存或锁。 [C++17 草案的栈展开](https://timsong-cpp.github.io/cppwp/n4659/except.ctor)

### 12. 异常安全的基本、强、不抛保证分别是什么？

**基本保证**要求失败后资源得到管理，对象仍保持有效状态。**强保证**要求操作失败时，承诺保护的状态保持操作前的值。**不抛保证**要求操作不以异常退出。本课先校验再赋值，异常时活动批大小保持为 4，体现了对这个配置变量的强保证。打印用于观测执行过程，已输出的日志会留在终端。 [Boost 异常安全指南](https://www.boost.org/doc/user-guide/exception-safety.html)

### 13. `noexcept` 函数抛出异常会怎样？析构函数呢？

如果异常试图逃出 `noexcept` 函数，程序会调用 `std::terminate`。因此本课故意抛异常的校验函数不声明为 `noexcept`。栈展开中，若析构又以异常退出，也会触发 `std::terminate`。实际资源的清理应设计为不让异常逃出析构函数。 [C++17 草案的终止条件](https://timsong-cpp.github.io/cppwp/n4659/except.terminate)

### 14. 传感器处理中怎样选错误处理方式？

只需要判断通过和拒绝类别，返回状态。只需要一个可能缺失的处理结果，用 `optional`。批处理既要交付有效观测又要记录拒绝原因，可以用 `variant<值类型, 错误类型>`。当前操作已经无法完成、上层负责决定如何处理时，可以抛异常。本课逐行处理用显式结果，配置更新用异常演示跨调用边界传递失败。

## 四、编译与验收

在 Ubuntu 的仓库根目录运行。骨架会打印样例和待完成提示，填完一个 TODO 就重新构建并核对对应用例。

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --target measurement_validation_demo
./build/exercises/12_measurement_validation/measurement_validation_demo
git diff --check
```

- [ ] 逐行校验覆盖负时间戳、合法零值、缺列、多列和同一行两项都错。最后得到 2 行通过、4 行拒绝。
- [ ] 两条成功观测保留正确的时间戳、轴顺序和数值。访问 `optional`、`variant` 前先检查结果。
- [ ] 记录第 5 行首先报告的原因和第 6 行继续处理的结果，能说清状态、`optional`、`variant` 各保留多少信息。
- [ ] 记录 `leave batch config` 和 `caught` 的顺序，解释为什么失败后当前批大小仍为 4。
- [ ] 口头复述三种失败各由哪一层处理。Debug 构建无警告，记录输出和疑问，检查 `git diff` 与 `git status --short`，完成后提交学习成果。
