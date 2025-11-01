//
// Created on 2025/10/29.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef LYJ_FORMATCONVERTER_H
#define LYJ_FORMATCONVERTER_H

#pragma once

#include <aki/jsbind.h>
#include <multimedia/player_framework/native_avformat.h>

namespace MediaUtils { // 放在一个命名空间里，避免命名冲突

class FormatConverter {
public:
    // 核心静态函数：将JS对象(aki::Value)的属性填充到OH_AVFormat中
    static bool ToNativeFormat(const aki::Value& jsFormat, OH_AVFormat* nativeFormat);
};

} // namespace MediaUtils

#endif //LYJ_FORMATCONVERTER_H
