# the minimum version of CMake.
cmake_minimum_required(VERSION 3.5.0)
project(MyApplication)

set(NATIVERENDER_ROOT_PATH ${CMAKE_CURRENT_SOURCE_DIR})

set(AKI_ROOT_PATH ${CMAKE_CURRENT_SOURCE_DIR}/../../../oh_modules/@ohos/aki)
set(CMAKE_MODULE_PATH ${AKI_ROOT_PATH})
find_package(Aki REQUIRED)

if(DEFINED PACKAGE_FIND_FILE)
    include(${PACKAGE_FIND_FILE})
endif()

include_directories(${NATIVERENDER_ROOT_PATH}
                    ${NATIVERENDER_ROOT_PATH}/include)

add_library(ohar SHARED napi_init.cpp AudioEncoder.h AudioEncoder.cpp AudioCapturer.h AudioCapturer.cpp FormatConverter.h FormatConverter.cpp MediaMuxer.h MediaMuxer.cpp)
target_link_libraries(ohar PUBLIC Aki::libjsbind) # 链接二进制依赖 & 头文件
target_link_libraries(ohar PUBLIC libace_napi.z.so)
target_link_libraries(ohar PUBLIC libohaudio.so)

