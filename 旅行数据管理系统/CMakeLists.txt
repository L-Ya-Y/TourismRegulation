cmake_minimum_required(VERSION 3.18)
project(TravelDataSystem)

# 1. 设置 PyTorch 的路径 (这里填入你截图里 print(x) 输出的上一级目录，或者直接指向 share/cmake)
# 建议直接指向 torch 的根目录，让 CMake 自动去找
set(CMAKE_PREFIX_PATH "C:/Users/ASUS/AppData/Local/Programs/Python/Python310/Lib/site-packages/torch")


# 2. 查找 Torch 包
find_package(Torch REQUIRED)

# 3. 定义你的可执行文件 (假设你的主文件叫 main.cpp)
add_executable(${PROJECT_NAME} main.cpp)

# 4. 链接 Torch 库
target_link_libraries(${PROJECT_NAME} "${TORCH_LIBRARIES}")

# 5. 设置 C++ 标准 (LibTorch 需要 C++17)
set_property(TARGET ${PROJECT_NAME} PROPERTY CXX_STANDARD 20)