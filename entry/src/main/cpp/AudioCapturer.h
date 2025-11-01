// AudioCapturer.h
#include <aki/jsbind.h>
#include <ohaudio/native_audiocapturer.h>
#include <ohaudio/native_audiostreambuilder.h>

class AudioCapturer {
public:
    // 构造函数接收 ArkTS 传来的配置对象
    AudioCapturer(aki::Value config);
    ~AudioCapturer();

    bool start();
    bool stop();
    bool release();

private:
    OH_AudioCapturer* nativeCapturer_ = nullptr;
    // 使用 aki::Callback 来处理来自 ArkTS 的回调函数
    aki::Callback<void(aki::ArrayBuffer)> onReadDataCallback_;
    
    // C-style callback function that invokes the member callback
    static int32_t OnReadData(OH_AudioCapturer* capturer, void* userData, void* buffer, int32_t length);
};