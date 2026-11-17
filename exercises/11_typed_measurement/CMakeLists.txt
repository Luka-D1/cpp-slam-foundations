add_executable(typed_measurement_demo main.cpp)

target_compile_features(typed_measurement_demo PRIVATE cxx_std_17)
target_compile_options(typed_measurement_demo PRIVATE -Wall -Wextra -Wpedantic)
