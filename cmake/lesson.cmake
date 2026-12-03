# 课程目标注册辅助宏。
# 约定：每课目录含 demo / exercise / solution 三个源文件，
# target 名由调用方给出，全局唯一，如 s0_01_build_demo。

function(_lesson_common target source)
  if(TARGET ${target})
    message(FATAL_ERROR "target 重复定义: ${target}")
  endif()
  add_executable(${target} "${source}")
  # 可执行文件放回对应课程目录，便于 README 中的路径写成 build/<stage>/<lesson>/
  get_filename_component(_src_dir "${source}" DIRECTORY)
  file(RELATIVE_PATH _rel "${PROJECT_SOURCE_DIR}" "${_src_dir}")
  set_target_properties(${target} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/${_rel}")
  target_compile_features(${target} PRIVATE cxx_std_17)
  target_include_directories(${target} PRIVATE "${PROJECT_SOURCE_DIR}/include")
  target_link_libraries(${target} PRIVATE Threads::Threads)
  # 分语言加警告选项，CUDA 文件走 nvcc，C++ 文件走 g++
  target_compile_options(${target} PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:-Wall>
    $<$<COMPILE_LANGUAGE:CXX>:-Wextra>
    $<$<COMPILE_LANGUAGE:CXX>:-Wpedantic>)
  if(WERROR)
    target_compile_options(${target} PRIVATE
      $<$<COMPILE_LANGUAGE:CXX>:-Werror>)
  endif()
endfunction()

function(_lesson_register_tests prefix kinds)
  foreach(kind IN LISTS kinds)
    add_test(NAME "${prefix}_${kind}" COMMAND "${prefix}_${kind}")
  endforeach()
endfunction()

# add_cpp_lesson(<相对路径> <target 前缀>)
# 例：add_cpp_lesson(stage0_bridge/lesson01_build_system s0_01_build)
function(add_cpp_lesson dir prefix)
  set(_registered)
  foreach(kind IN ITEMS demo exercise solution)
    set(src "${dir}/${kind}.cpp")
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/${src}")
      _lesson_common("${prefix}_${kind}" "${CMAKE_CURRENT_SOURCE_DIR}/${src}")
      # 练习是填空桩，默认不进 CTest，避免未做完时红；只把示例与答案设为必绿
      if(kind STREQUAL "demo" OR kind STREQUAL "solution")
        list(APPEND _registered "${kind}")
      endif()
    endif()
  endforeach()
  _lesson_register_tests("${prefix}" "${_registered}")
endfunction()

# add_cuda_lesson(<相对路径> <target 前缀>)
# 仅在 CUDA 可用时由顶层调用；源文件为 .cu
function(add_cuda_lesson dir prefix)
  set(_registered)
  foreach(kind IN ITEMS demo exercise solution)
    set(src "${CMAKE_CURRENT_SOURCE_DIR}/${dir}/${kind}.cu")
    if(EXISTS "${src}")
      _lesson_common("${prefix}_${kind}" "${src}")
      set_target_properties(${prefix}_${kind} PROPERTIES
        CUDA_STANDARD 17
        CUDA_STANDARD_REQUIRED ON)
      target_link_libraries(${prefix}_${kind} PRIVATE CUDA::cudart ${ARGN})
      if(kind STREQUAL "demo" OR kind STREQUAL "solution")
        list(APPEND _registered "${kind}")
      endif()
    endif()
  endforeach()
  _lesson_register_tests("${prefix}" "${_registered}")
endfunction()
