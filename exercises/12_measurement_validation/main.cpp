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
//constexpr 用于声明一个编译期常量
//std::size_t 无符号整数类型
//kExpectedColumns 预期的数据列数 k是一种工程命名风格 用来提醒阅读者这是一个常量
//所以这行代码还是比较清晰的 就相当于定义了一个可以在编译期读取的无量纲对象



struct RawMeasurement { //RawMeasurement 原始观测
  int line_number;
  std::int64_t timestamp_ms;  //精确具有64宽度的有符号整数类型 此处通过<cstdint>获得
  std::vector<double> columns; //
};

struct ValidMeasurement { //Validmeasurement 合法观测
  std::int64_t timestamp_ms;
  std::array<double, kExpectedColumns> acceleration_mps2;
};

enum class ValidationStatus { Ok, InvalidTimestamp, WrongColumnCount };
//ValidationStatus 校验状态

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

const char *statusLabel(ValidationStatus status)  //const char* 函数返回指向只读字符的指针
{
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
  //这一行是结构化绑定 将一个具有多个元素的对象拆分为多个名称
  //可以近似理解为：const auto& ax = measurement.acceleration_mps2[0]
  //               const auto& ay = measurement.acceleration_mps2[1]



  std::cout << "timestamp=" << measurement.timestamp_ms << " ms, a=(" << ax
            << ", " << ay << ", " << az << ") m/s^2\n";
}

// TODO 1A 在这里定义 ValidationStatus validateStatus(const RawMeasurement &row)。
// 按时间戳、列数的顺序校验，只返回第一个错误或 Ok。
ValidationStatus validateStatus (const RawMeasurement &row)
{
  if ( row.timestamp_ms < 0) {return ValidationStatus::InvalidTimestamp;
  } else if ( row.columns.size() != kExpectedColumns ) {
    return ValidationStatus::WrongColumnCount; 
  } else {return ValidationStatus::Ok; }
}


void demoReturnStatus() {
  std::cout << "\n=== 实验 1 返回状态 ===\n";
  int accepted = 0;
  int rejected = 0 ;
  for (const auto &row : kExampleRows) {
    std::cout << "line " << row.line_number << ", timestamp=" << row.timestamp_ms
              << " ms, columns=" << row.columns.size() << '\n';
    // TODO 1B 调用 validateStatus，用 statusLabel 打印每行状态。

    const auto status = validateStatus (row);
    if ( status == ValidationStatus::Ok ) { accepted ++ ;
    } else { rejected ++ ;} 
    std::cout << statusLabel (status) << '\n';
  }
  // TODO 1C 统计通过和拒绝的行数，核对后续行仍被处理。
  std::cout << "统计通过的数据有：" << accepted << "条\n" ; 
  std::cout << "统计未通过的数据有：" << rejected << "条\n" ; 
}

// TODO 2A 在这里定义 ValidMeasurement makeMeasurement(const RawMeasurement &row)
// 和 std::optional<ValidMeasurement> tryMeasurement(const RawMeasurement &row)。
// 先调用 validateStatus。通过后才可取三轴数据，失败则返回 std::nullopt。
ValidMeasurement makeMeasurement (const RawMeasurement &row){
  ValidMeasurement measurement{};
  measurement.timestamp_ms = row.timestamp_ms;
  
  for (std::size_t i = 0; i < kExpectedColumns ; ++i ){
    measurement.acceleration_mps2[i] = row.columns[i];
  }

  return measurement;
}

std::optional<ValidMeasurement>
tryMeasurement(const RawMeasurement& row){
  const auto status = validateStatus(row);
  if (status != ValidationStatus::Ok) {
    return std::nullopt;
  } else { return makeMeasurement(row); }


}


void demoOptional() {
  std::cout << "\n=== 实验 2 optional 表示有值或无值 ===\n";
  // TODO 2B 遍历 kExampleRows。判断结果有值后再解引用，用 printMeasurement 打印。
  for ( const auto& row : kExampleRows){
    const auto res = tryMeasurement(row);
    if (res.has_value()) { printMeasurement(*res);}
    else { std::cout << "line " << row.line_number << ": no valid measurement" << '\n';}
  }

}

// TODO 3A 在这里定义 ValidationResult validateMeasurement(const RawMeasurement &row)。
// 复用 validateStatus 和 makeMeasurement。失败结果记录状态与行号。
ValidationResult validataMeasurement (const RawMeasurement &row){
  
    const auto res = validateStatus (row);
    if (res == ValidationStatus::Ok ){ return makeMeasurement(row); 
    } else {return ValidationError{validateStatus(row) , row.line_number};}


}

void demoVariant() {
  std::cout << "\n=== 实验 3 variant 保留成功值或失败原因 ===\n";
  // TODO 3B 遍历 kExampleRows，用 std::get_if 获取当前结果。
  for (const auto& row: kExampleRows){
    const auto res = validataMeasurement(row);
    auto p = std::get_if<ValidMeasurement>(&res);
    if ( p!= nullptr ) { printMeasurement(*p);
    }else {
      auto q = std::get_if<ValidationError>(&res);
      std::cout << q ->line_number << ": " << statusLabel (q->status) <<'\n';

    }


  }
  // 成功时打印观测，失败时打印行号和 statusLabel，然后继续处理下一行。
}

class ScopeTrace {
public:
  explicit ScopeTrace(const char *name) : name_(name) {  //explicit防止构造函数被用于隐式类型转换
    std::cout << "enter " << name_ << '\n';
  }

  ~ScopeTrace() { std::cout << "leave " << name_ << '\n'; }

private:
  const char *name_;
};

// TODO 4A 在这里定义 void requireValidBatchSize(int batch_size)。
// batch_size <= 0 时抛出 std::runtime_error("batch size must be positive")。
void requireValidBatchSize(int batch_size){
  if (batch_size <= 0) {
    throw std::runtime_error("batch size must be positive");
  }


}





void demoExceptions() {
  std::cout << "\n=== 实验 4 异常、栈展开与状态更新 ===\n";
  const std::array<int, 2> requested_sizes{4, 0};
  int active_batch_size = 2;
  std::cout << "initial active size=" << active_batch_size << '\n';
  for (const int requested_size : requested_sizes) {
    std::cout << "requested size=" << requested_size << '\n';

    // TODO 4B 在 try 内创建 ScopeTrace，先校验，再修改 active_batch_size。

    try{
    ScopeTrace trace ("bacth config");
    requireValidBatchSize(requested_size);
    // 把 active_batch_size 改成可修改变量。按 const 引用捕获并打印 what()。
    active_batch_size = requested_size;
    }
    
    // 在 try/catch 之后打印 active_batch_size，观察失败时它是否仍为 4。
  
  catch (const std::runtime_error& error){
    std::cout << "caught: " << error.what() << '\n';
  }
  std::cout << "active size=" << active_batch_size << '\n';
}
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
