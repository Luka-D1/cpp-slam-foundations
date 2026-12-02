#include <array>
#include <cstddef>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <variant>
#include <vector>

constexpr std::size_t kExpectedColumns = 3;

struct RawMeasurement {
  int line_number;
  std::int64_t timestamp_ms;
  std::vector<double> columns;
};

struct ValidMeasurement {
  std::int64_t timestamp_ms;
  std::array<double, kExpectedColumns> acceleration_mps2;
};

enum class ValidationStatus { Ok, InvalidTimestamp, WrongColumnCount };

struct ValidationError {
  ValidationStatus status;
  int line_number;
};

using ValidationResult = std::variant<ValidMeasurement, ValidationError>;

const std::array<RawMeasurement, 6> kExampleRows{{
    {2, 100, {0.10, 0.20, 9.80}},
    {3, -1, {0.10, 0.20, 9.80}},
    {4, 110, {0.10, 0.20}},
    {5, -2, {0.10, 0.20, 9.80, 1.00}},
    {6, 0, {0.00, -0.25, 9.81}},
    {7, 120, {0.10, 0.20, 9.80, 1.00}},
}};

const char *statusLabel(ValidationStatus status) {
  switch (status) {
  case ValidationStatus::Ok:
    return "ok";
  case ValidationStatus::InvalidTimestamp:
    return "invalid timestamp";
  case ValidationStatus::WrongColumnCount:
    return "wrong column count";
  }
  return "unknown status";
}

void printMeasurement(const ValidMeasurement &measurement) {
  const auto &[ax, ay, az] = measurement.acceleration_mps2;
  std::cout << "timestamp=" << measurement.timestamp_ms << " ms, a=(" << ax
            << ", " << ay << ", " << az << ") m/s^2\n";
}

// TODO 1A 在这里定义 ValidationStatus validateStatus(const RawMeasurement &row)。
// 按时间戳、列数的顺序校验，只返回第一个错误或 Ok。

void demoReturnStatus() {
  std::cout << "\n=== 实验 1 返回状态 ===\n";
  for (const auto &row : kExampleRows) {
    std::cout << "line " << row.line_number << ", timestamp=" << row.timestamp_ms
              << " ms, columns=" << row.columns.size() << '\n';
    // TODO 1B 调用 validateStatus，用 statusLabel 打印每行状态。
  }
  // TODO 1C 统计通过和拒绝的行数，核对后续行仍被处理。
  std::cout << "待完成：逐行打印状态并汇总。\n";
}

// TODO 2A 在这里定义 ValidMeasurement makeMeasurement(const RawMeasurement &row)
// 和 std::optional<ValidMeasurement> tryMeasurement(const RawMeasurement &row)。
// 先调用 validateStatus。通过后才可取三轴数据，失败则返回 std::nullopt。

void demoOptional() {
  std::cout << "\n=== 实验 2 optional 表示有值或无值 ===\n";
  // TODO 2B 遍历 kExampleRows。判断结果有值后再解引用，用 printMeasurement 打印。
  std::cout << "待完成：打印有值的观测，跳过空结果。\n";
}

// TODO 3A 在这里定义 ValidationResult validateMeasurement(const RawMeasurement &row)。
// 复用 validateStatus 和 makeMeasurement。失败结果记录状态与行号。

void demoVariant() {
  std::cout << "\n=== 实验 3 variant 保留成功值或失败原因 ===\n";
  // TODO 3B 遍历 kExampleRows，用 std::get_if 获取当前结果。
  // 成功时打印观测，失败时打印行号和 statusLabel，然后继续处理下一行。
  std::cout << "待完成：区分结果类型并打印观测或拒绝原因。\n";
}

class ScopeTrace {
public:
  explicit ScopeTrace(const char *name) : name_(name) {
    std::cout << "enter " << name_ << '\n';
  }

  ~ScopeTrace() { std::cout << "leave " << name_ << '\n'; }

private:
  const char *name_;
};

// TODO 4A 在这里定义 void requireValidBatchSize(int batch_size)。
// batch_size <= 0 时抛出 std::runtime_error("batch size must be positive")。

void demoExceptions() {
  std::cout << "\n=== 实验 4 异常、栈展开与状态更新 ===\n";
  const std::array<int, 2> requested_sizes{4, 0};
  const int active_batch_size = 2;
  std::cout << "initial active size=" << active_batch_size << '\n';
  for (const int requested_size : requested_sizes) {
    std::cout << "requested size=" << requested_size << '\n';
    // TODO 4B 在 try 内创建 ScopeTrace，先校验，再修改 active_batch_size。
    // 把 active_batch_size 改成可修改变量。按 const 引用捕获并打印 what()。
    // 在 try/catch 之后打印 active_batch_size，观察失败时它是否仍为 4。
  }
  std::cout << "待完成：观察 0 抛出异常时的析构顺序和配置值。\n";
}

int main() {
  std::cout << std::fixed << std::setprecision(2);
  std::cout << "lesson 12: measurement validation\n";
  demoReturnStatus();
  demoOptional();
  demoVariant();
  demoExceptions();
  return 0;
}
