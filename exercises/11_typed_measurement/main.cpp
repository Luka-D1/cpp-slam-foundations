#include <iomanip>
#include <iostream>
#include <type_traits>

// 两类观测共用时间戳和值字段，单位标签由调用者提供。
enum class Unit { Count, Meter };

const char *unitLabel(Unit unit) {
  switch (unit) {
  case Unit::Count:
    return "count";
  case Unit::Meter:
    return "m";
  }
  return "unknown";
}

// TODO 1A 在这里定义函数模板 difference。
// 两个形参和返回值都用 T，计算 current - previous。
template <typename T>
T difference (T current, T previous)
{
  return current - previous ;
}




void demoFunctionTemplate() {
  std::cout << "\n=== 实验 1 函数模板与实参推导 ===\n";
  const int current_count = 107;
  const int previous_count = 100;
  const double current_m = 2.75;
  const double previous_m = 1.50;

  std::cout << "计数读数 " << previous_count << " -> " << current_count << '\n';
  std::cout << "残差读数 " << previous_m << " -> " << current_m << " m\n";

  // TODO 1B 调用 difference 计算两个差值，用 auto 保存并打印。
  auto count_diff = difference(current_count, previous_count);
  auto res_diff = difference(current_m, previous_m);
  // auto test = difference(current_count, previous_m);

  // 两个差值分别应为 7 和 1.25。用 decltype 和静态断言核对类型。
  static_assert(
    std::is_same_v<decltype(count_diff), int>,
    "count shoule be int"
  );


/*   static_assert(
    std::is_same_v<decltype(test),double>,
    "res should be double"
  ); */

    static_assert(
  std::is_same_v<decltype(res_diff),double>,
  "res should be double"
);

  std::cout << "count_diff: " << count_diff << '\n';
  std::cout << "res_diff: " << res_diff << '\n';


} 

// TODO 2A 在这里定义类模板 Measurement<T>。
// 使用 struct，提供 int timestamp_ms、T value 和 Unit unit 三个字段。
template <typename T>
struct Measurement {
  int timestamp_ms ;
  T value ;
  Unit unit ;

};




void demoClassTemplate() {
  std::cout << "\n=== 实验 2 用 Measurement<T> 表达观测 ===\n";

  // TODO 2B 分别构造 Measurement<int> 和 Measurement<double>：
  Measurement <int> count_measurement{
    100, 7, Unit::Count
  };

  Measurement<double> residual_measurement{
      125, 1.25, Unit::Meter
  };
  // 100 ms 时的 7 count、125 ms 时的 1.25 m。
  // 读取三项成员，用 unitLabel 把单位转换成可读文本。
  std::cout << "count_measurement: " << "timestamp_ms: " << count_measurement.timestamp_ms 
            << "ms, value= " << count_measurement.value << ", unit= " << unitLabel(count_measurement.unit)<< '\n';

   std::cout << "residual_measurement: " << "timestamp_ms: " << residual_measurement.timestamp_ms 
            << "ms, value= " << residual_measurement.value << ", unit= " << unitLabel(residual_measurement.unit)<< '\n';




}

void demoTypeDeduction() {
  std::cout << "\n=== 实验 3 auto、引用与 decltype ===\n";
  const double stored_residual_m = 1.25;
  std::cout << "原始读数=" << stored_residual_m << " m\n";

  // TODO 3 用 auto 建立副本，用 const auto & 建立只读引用。
  auto copy = stored_residual_m ; 
  const auto& view = stored_residual_m;

  // 将副本改成 2.50，打印副本和引用。用 static_assert 核对讲义中的四个类型。
  copy = 2.50 ;
  std::cout << "After revise: copy = " << copy << '\n';
  std::cout << "After revise: view = " << view << '\n'; 

  static_assert(
    std::is_same_v<decltype(copy), double>
  );

  static_assert(
    std::is_same_v<decltype(view), const double&>
  );

  static_assert(
    std::is_same_v<decltype(stored_residual_m), const double>
  );

  static_assert(
    std::is_same_v<decltype((stored_residual_m)), const double&>
  );



}

// TODO 4A 在这里定义 constexpr double metersToCentimeters(double meters)。
constexpr double metersToCentimeters(double meters){
    return meters * 100.0 ;
}



void demoEnumAndConstexpr() {
  std::cout << "\n=== 实验 4 单位标签与 constexpr 换算 ===\n";
  const Unit unit = Unit::Meter;
  std::cout << "观测单位=" << unitLabel(unit) << '\n';

  // TODO 4B 在 static_assert 中核对 1.25 m -> 125.0 cm。
  // 用 unit == Unit::Meter 判断是否换算。再用 Unit::Count 核对跳过分支。
  
  Measurement<double> test{
    125, 1.25, Unit::Count
  };
  if (test.unit == Unit::Meter)
  {
    auto res = metersToCentimeters (test.value);
    std::cout << "After change: res= " << res << '\n';
  } else{
    std::cout << "Pass metersToCentimeters." << '\n';
  };

  static_assert(
    metersToCentimeters(1.25) == 125.0
  );
}

int main() {
  std::cout << std::boolalpha << std::fixed << std::setprecision(2);
  std::cout << "lesson 11: typed measurement\n";
  demoFunctionTemplate();
  demoClassTemplate();
  demoTypeDeduction();
  demoEnumAndConstexpr();
  return 0;
}
