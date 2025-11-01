//
// Created on 2025/10/29.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#include "FormatConverter.h"
#include <vector>

namespace MediaUtils {

bool FormatConverter::ToNativeFormat(const aki::Value& jsFormat, OH_AVFormat* nativeFormat) {
    if (!jsFormat.IsObject() || nativeFormat == nullptr) {
        return false;
    }

    // 获取JS对象的所有key
    aki::Value keys = aki::Value::FromGlobal("Object")["keys"](jsFormat);
    std::vector<std::string> keyVec = keys.As<std::vector<std::string>>();

    // 遍历所有key
    for (const auto& key : keyVec) {
        aki::Value value = jsFormat[key]; // 获取key对应的value

        // --- 智能类型判断 ---
        if (value.IsNumber()) {
            // 在JS中，数字不区分int, long, float, double。我们需要做一些猜测或约定。
            // 简单的策略是：如果没有小数点，就当 long/int 处理；有就当 double 处理。
            // 更好的策略是根据 key 的名称来判断，但为了通用性，我们先用简单策略。
            std::string valStr = value.As<std::string>();
            if (valStr.find('.') != std::string::npos) {
                // 是浮点数
                OH_AVFormat_SetDoubleValue(nativeFormat, key.c_str(), value.As<double>());
            } else {
                // 是整数，为了兼容性，统一用 long
                OH_AVFormat_SetLongValue(nativeFormat, key.c_str(), value.As<long long>());
            }
        } else if (value.IsString()) {
            OH_AVFormat_SetStringValue(nativeFormat, key.c_str(), value.As<std::string>().c_str());
        } else if (value.IsObject() && value["byteLength"].IsNumber()) { 
            // 这是一个聪明的技巧：判断它是不是一个 ArrayBuffer。
            // 如果一个JS对象有 `byteLength` 属性，它很可能就是 ArrayBuffer 或 TypedArray。
            aki::ArrayBuffer buffer = value.As<aki::ArrayBuffer>();
            OH_AVFormat_SetBuffer(nativeFormat, key.c_str(), buffer.GetData(), buffer.GetLength());
        }
        // 注意：OH_AVFormat_SetIntBuffer 需要特殊处理，因为JS侧传过来的可能是一个数字数组。
        else if (value.IsArray()) {
            // 尝试将其转换为 int32_t 数组
            try {
                std::vector<int32_t> intVec = value.As<std::vector<int32_t>>();
                if (!intVec.empty()) {
                   OH_AVFormat_SetIntBuffer(nativeFormat, key.c_str(), intVec.data(), intVec.size());
                }
            } catch (const std::exception& e) {
                // 转换失败，可能不是int数组，忽略或打印日志
            }
        }
        // ... 可以继续添加其他类型的判断
    }
    return true;
}

} // namespace MediaUtils