cmake_minimum_required(VERSION 3.22)

project(C_TO_CPP
  VERSION 0.1.0
  DESCRIPTION "C 工程师到 C++17 / GPU / 小模型 Agent 的学习工程"
  LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_CUDA "构建 CUDA 课程（需要 nvcc 与 NVIDIA GPU）" ON)
option(WERROR "示例与答案开启 -Werror" OFF)

message(STATUS "C++ 编译器: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")

include(CTest)
enable_testing()
find_package(Threads REQUIRED)
include(cmake/lesson.cmake)

# ---------------- CUDA 检测 ----------------
# CMP0104=NEW（CMake 3.18+）要求 CUDA_ARCHITECTURES 在 enable_language 之前设置
set(CUDA_AVAILABLE FALSE)
if(ENABLE_CUDA)
  include(CheckLanguage)
  check_language(CUDA)
  if(CMAKE_CUDA_COMPILER)
    set(CMAKE_CUDA_ARCHITECTURES "89" CACHE STRING
        "目标 GPU 架构（RTX 4090 = 89；可用 -DCMAKE_CUDA_ARCHITECTURES=80 覆盖）")
    enable_language(CUDA)
    set(CMAKE_CUDA_STANDARD 17)
    set(CMAKE_CUDA_STANDARD_REQUIRED ON)
    find_package(CUDAToolkit REQUIRED)
    set(CUDA_AVAILABLE TRUE)
    message(STATUS "CUDA ${CMAKE_CUDA_COMPILER_VERSION} 可用，架构 ${CMAKE_CUDA_ARCHITECTURES}")
  else()
    message(STATUS "未找到 nvcc：跳过 CUDA 课程，纯 C++ 课程不受影响")
  endif()
endif()

# ---------------- Stage 0：C → C++ 过渡 ----------------
add_cpp_lesson(stage0_bridge/lesson01_build_system       s0_01_build)
add_cpp_lesson(stage0_bridge/lesson02_reference_const    s0_02_ref)
add_cpp_lesson(stage0_bridge/lesson03_auto_init_nullptr  s0_03_auto)
add_cpp_lesson(stage0_bridge/lesson04_functions          s0_04_func)

# ---------------- Stage 1：面向对象与 RAII ----------------
add_cpp_lesson(stage1_oop/lesson05_class_encapsulation  s1_05_class)
add_cpp_lesson(stage1_oop/lesson06_move_rule_of_five    s1_06_move)
add_cpp_lesson(stage1_oop/lesson07_smart_pointers       s1_07_smartptr)
add_cpp_lesson(stage1_oop/lesson08_inheritance_polymorph s1_08_poly)
add_cpp_lesson(stage1_oop/lesson09_operators            s1_09_op)

# ---------------- Stage 2：STL 与 C++17 ----------------
add_cpp_lesson(stage2_stl/lesson10_containers        s2_10_container)
add_cpp_lesson(stage2_stl/lesson11_algorithms        s2_11_algo)
add_cpp_lesson(stage2_stl/lesson12_lambda_function   s2_12_lambda)
add_cpp_lesson(stage2_stl/lesson13_cpp17_language    s2_13_lang)
add_cpp_lesson(stage2_stl/lesson14_optional_variant  s2_14_variant)

# ---------------- Stage 3：模板与泛型 ----------------
add_cpp_lesson(stage3_templates/lesson15_templates      s3_15_template)
add_cpp_lesson(stage3_templates/lesson16_variadic_fold  s3_16_variadic)
add_cpp_lesson(stage3_templates/lesson17_type_traits    s3_17_traits)

# ---------------- Stage 4：并发 ----------------
add_cpp_lesson(stage4_concurrency/lesson18_thread_mutex  s4_18_thread)
add_cpp_lesson(stage4_concurrency/lesson19_cond_atomic   s4_19_cond)
add_cpp_lesson(stage4_concurrency/lesson20_future_memory s4_20_future)

# ---------------- Stage 5：CUDA 并行编程 ----------------
if(CUDA_AVAILABLE)
  add_cuda_lesson(stage5_cuda/lesson21_kernel_threads s5_21_kernel)
  add_cuda_lesson(stage5_cuda/lesson22_vector_add     s5_22_vecadd)
  add_cuda_lesson(stage5_cuda/lesson23_shared_reduction s5_23_reduce)
  add_cuda_lesson(stage5_cuda/lesson24_streams_cublas s5_24_stream CUDA::cublas)
endif()

# ---------------- Stage 6：小模型 Agent ----------------
add_cpp_lesson(stage6_agent/lesson25_tensor_infer  s6_25_tensor)
add_cpp_lesson(stage6_agent/lesson26_agent_loop    s6_26_agent)
add_cpp_lesson(stage6_agent/lesson27_cuda_agent    s6_27_cuda)

# CUDA 可用时，为第 27 课接入 GPU backend；否则 exercise/solution 走 #else 的 CPU 回退
if(CUDA_AVAILABLE AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/stage6_agent/lesson27_cuda_agent/cuda_mlp.cu")
  add_library(cuda_mlp STATIC stage6_agent/lesson27_cuda_agent/cuda_mlp.cu)
  target_include_directories(cuda_mlp PUBLIC "${PROJECT_SOURCE_DIR}/include")
  target_link_libraries(cuda_mlp PUBLIC CUDA::cudart)
  set_target_properties(cuda_mlp PROPERTIES CUDA_STANDARD 17 CUDA_STANDARD_REQUIRED ON)
  foreach(t IN ITEMS s6_27_cuda_demo s6_27_cuda_exercise s6_27_cuda_solution)
    if(TARGET ${t})
      target_compile_definitions(${t} PRIVATE USE_CUDA=1)
      target_link_libraries(${t} PRIVATE cuda_mlp)
    endif()
  endforeach()
endif()
