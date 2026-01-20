cmake_minimum_required(VERSION 4.0)
project(BtcK)

set(BUILD_KERNEL_LIB ON)
set(ENABLE_IPC OFF)

include(FetchContent)
FetchContent_Declare(Bitcoin
  GIT_REPOSITORY https://github.com/bitcoin/bitcoin.git
  )
FetchContent_MakeAvailable(Bitcoin)
FetchContent_GetProperties(Bitcoin SOURCE_DIR Bitcoin_SOURCE_DIR)

add_library(btck)
target_sources(btck
  PUBLIC FILE_SET HEADERS BASE_DIRS include FILES
    include/btck.hpp
    include/btck/primitives.hpp
  PRIVATE
    src/btck_primitives.cpp
  )

target_compile_features(btck PUBLIC cxx_std_20)

target_link_libraries(btck PRIVATE bitcoinkernel)
target_include_directories(btck PRIVATE ${Bitcoin_SOURCE_DIR}/src)

add_executable(btck_test
  test/transaction.cpp
  )
target_link_libraries(btck_test PRIVATE btck)
