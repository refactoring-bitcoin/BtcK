cmake_minimum_required(VERSION 4.0)
project(BtcK)

set(BUILD_KERNEL_LIB ON)
set(ENABLE_IPC OFF)

include(FetchContent)
FetchContent_Declare(Bitcoin
  GIT_REPOSITORY https://github.com/bitcoin/bitcoin.git
  EXCLUDE_FROM_ALL
  )
FetchContent_MakeAvailable(Bitcoin)
FetchContent_GetProperties(Bitcoin SOURCE_DIR Bitcoin_SOURCE_DIR)

FetchContent_Declare(beman.any_view
  GIT_REPOSITORY https://github.com/bemanproject/any_view.git
  GIT_TAG main
  EXCLUDE_FROM_ALL
  )
FetchContent_MakeAvailable(beman.any_view)

add_library(btck)
target_sources(btck
  PUBLIC FILE_SET HEADERS BASE_DIRS include FILES
    include/btck.hpp
    include/btck/primitives.hpp
  PRIVATE
    src/btck_primitives.cpp
  )

target_compile_features(btck PUBLIC cxx_std_20)

target_link_libraries(btck
  PUBLIC beman::any_view
  PRIVATE bitcoinkernel
  )
target_include_directories(btck PRIVATE ${Bitcoin_SOURCE_DIR}/src)

add_executable(btck_test
  test/transaction.cpp
  )
target_link_libraries(btck_test PRIVATE btck)
