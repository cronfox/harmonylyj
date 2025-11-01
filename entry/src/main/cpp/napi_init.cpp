#include <aki/jsbind.h> // 引入 AKI

#include <ohaudio/native_audiocapturer.h>
#include <ohaudio/native_audio_routing_manager.h>
#include <ohaudio/native_audio_device_base.h>


#include <multimedia/player_framework/native_avcodec_audiocodec.h>
#include <multimedia/native_audio_channel_layout.h>
#include <multimedia/player_framework/native_avcapability.h>
#include <multimedia/player_framework/native_avcodec_base.h>
#include <multimedia/player_framework/native_avformat.h>
#include <multimedia/player_framework/native_avbuffer.h>


/**
 * @brief 定义一个结构体来清晰地表示音频设备信息。
 * AKI 将会自动把这个结构体转换为 JavaScript 对象。
 */
struct AudioDeviceInfo {
    uint32_t id;
    int32_t type;
    int32_t role;
    std::string name;
    std::string address;
};

/**
 * @brief 核心业务函数：获取所有输入音频设备。
 * 返回一个包含设备信息的 vector。AKI 会自动将此 vector 转换为 JavaScript 数组。
 * 这个函数现在是纯 C++，没有任何 N-API 依赖。
 * @return std::vector<AudioDeviceInfo> 设备信息列表。如果出错则返回空列表。
 */
std::vector<AudioDeviceInfo> getRecorderAudioDevices() {
    std::vector<AudioDeviceInfo> resultVector;

    // 1. 获取音频路由管理器
    OH_AudioRoutingManager *routingManager = nullptr;
    OH_AudioCommon_Result result = OH_AudioManager_GetAudioRoutingManager(&routingManager);
    if (result != AUDIOCOMMON_RESULT_SUCCESS || routingManager == nullptr) {
        // 出错时，简单地返回一个空列表
        return resultVector;
    }

    // 2. 获取所有输入音频设备
    OH_AudioDeviceDescriptorArray *devices = nullptr;
    result = OH_AudioRoutingManager_GetDevices(routingManager, AUDIO_DEVICE_FLAG_INPUT, &devices);
    if (result != AUDIOCOMMON_RESULT_SUCCESS || devices == nullptr) {
        return resultVector;
    }

    // 3. 遍历设备列表，填充我们的 C++ 结构体
    for (uint32_t i = 0; i < devices->size; ++i) {
        OH_AudioDeviceDescriptor* descriptor = devices->descriptors[i];
        if (descriptor == nullptr) {
            continue;
        }

        AudioDeviceInfo deviceInfo;
        
        // 使用 getter 函数获取设备属性
        OH_AudioDeviceDescriptor_GetDeviceId(descriptor, &deviceInfo.id);
        OH_AudioDeviceDescriptor_GetDeviceType(descriptor, (OH_AudioDevice_Type*)&deviceInfo.type);
        OH_AudioDeviceDescriptor_GetDeviceRole(descriptor, (OH_AudioDevice_Role*)&deviceInfo.role);

        char *displayNameVal = nullptr;
        if (OH_AudioDeviceDescriptor_GetDeviceDisplayName(descriptor, &displayNameVal) == AUDIOCOMMON_RESULT_SUCCESS && displayNameVal) {
            deviceInfo.name = displayNameVal;
        }

        char *addressVal = nullptr;
        if (OH_AudioDeviceDescriptor_GetDeviceAddress(descriptor, &addressVal) == AUDIOCOMMON_RESULT_SUCCESS && addressVal) {
            deviceInfo.address = addressVal;
        }

        resultVector.push_back(deviceInfo);
    }

    // 4. 释放原生资源，非常重要！
    OH_AudioRoutingManager_ReleaseDevices(routingManager, devices);

    return resultVector;
}
/**
 * @brief 绑定 AudioDeviceInfo 结构体。
 * AKI 需要知道这个结构体的哪些成员需要被映射到 JavaScript 对象属性。
 */
JSBIND_CLASS(AudioDeviceInfo) {
    JSBIND_PROPERTY(id);
    JSBIND_PROPERTY(type);
    JSBIND_PROPERTY(role);
    JSBIND_PROPERTY(name);
    JSBIND_PROPERTY(address);
}



#include "AudioEncoder.h"

JSBIND_CLASS(AudioEncoder) {
    JSBIND_CONSTRUCTOR<std::string>(); // 构造函数，接收一个字符串 (mimeType)
    JSBIND_METHOD(configure);          // 绑定 configure 方法
    JSBIND_METHOD(setOutputCallback);  // 绑定设置回调的方法
    JSBIND_METHOD(start);              // 绑定 start 方法
    JSBIND_METHOD(pushInputData);      // 绑定 pushInputData 方法
    JSBIND_METHOD(stop);               // 绑定 stop 方法
}

/**
 * @brief 绑定全局函数。
 * 将我们的 C++ 函数 getRecorderAudioDevices 暴露给 JavaScript。
 */
JSBIND_GLOBAL() {
    JSBIND_FUNCTION(getRecorderAudioDevices);
}

/**
 * @brief 注册整个插件（模块）。
 * 模块名 "ohar" 与你之前的 nm_modname 保持一致。
 */
JSBIND_ADDON(ohar)
