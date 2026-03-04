cmake_minimum_required(VERSION 3.10)
project(SimpleRasterizer)

# Устанавливаем стандарт C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Ищем OpenCV
find_package(OpenCV REQUIRED)

# Включаем заголовочные файлы OpenCV
include_directories(${OpenCV_INCLUDE_DIRS})

# Добавляем исполняемый файл
add_executable(${PROJECT_NAME} src/main.cpp)

# Связываем проект с библиотеками OpenCV
target_link_libraries(${PROJECT_NAME} ${OpenCV_LIBS})