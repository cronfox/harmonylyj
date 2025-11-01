//
// Created on 2025/10/29.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#include "AudioEncoder.h"
// 构造函数：创建编码器实例
AudioEncoder::AudioEncoder(const std::string& mimeType) {
    nativeEncoder_ = OH_AudioCodec_CreateByMime(mimeType.c_str(), true); // true表示创建编码器
    if (!nativeEncoder_) {
        // 如果创建失败，可以抛出异常，AKI会把它传给JS
        throw std::runtime_error("Failed to create audio encoder for mime: " + mimeType);
    }
}

// 析构函数：释放资源，非常重要！
AudioEncoder::~AudioEncoder() {
    if (nativeEncoder_) {
        OH_AudioCodec_Destroy(nativeEncoder_);
        nativeEncoder_ = nullptr; // 好习惯：释放后置空
    }
}
bool AudioEncoder::configure(aki::Value config) {
    OH_AVFormat* format = OH_AVFormat_Create();
    
    // 从 aki::Value (JS对象) 中取出配置项
    // config["sampleRate"].As<int>() 的意思是：获取JS对象config的'sampleRate'属性，并把它转成C++的int类型
    OH_AVFormat_SetIntValue(format, OH_MD_KEY_AUD_SAMPLE_RATE, config["sampleRate"].As<int>());
    OH_AVFormat_SetIntValue(format, OH_MD_KEY_AUD_CHANNEL_COUNT, config["channelCount"].As<int>());
    OH_AVFormat_SetLongValue(format, OH_MD_KEY_BITRATE, config["bitrate"].As<long long>());
    OH_AVFormat_SetIntValue(format, OH_MD_KEY_PROFILE, config["profile"].As<int>());
    OH_AVFormat_SetIntValue(format, OH_MD_KEY_AUDIO_SAMPLE_FORMAT, config["sampleFormat"].As<int>());
    OH_AVFormat_SetLongValue(format, OH_MD_KEY_CHANNEL_LAYOUT, config["channelLayout"].As<long long>());

    // 注册C风格的回调函数
    OH_AVCodecCallback cb = {&OnError, &OnOutputFormatChanged, &OnInputBufferAvailable, &OnOutputBufferAvailable};
    // 关键一步：把 `this` (当前C++对象实例) 作为 userData 传进去！
    // 这样我们就能在静态回调函数里找到是哪个 "遥控器" 触发的回调
    OH_AudioCodec_RegisterCallback(nativeEncoder_, cb, this);
    
    int32_t ret = OH_AudioCodec_Configure(nativeEncoder_, format);
    OH_AVFormat_Destroy(format); // format用完就销毁
    return ret == AV_ERR_OK;
}

void AudioEncoder::setOutputCallback(std::function<void(aki::ArrayBuffer, aki::Value)> callback) {
    onOutputAvailableCallback_ = callback;
}


// 开始
bool AudioEncoder::start() {
    // 准备工作
    if (OH_AudioCodec_Prepare(nativeEncoder_) != AV_ERR_OK) {
        return false;
    }
    // 正式开始
    return OH_AudioCodec_Start(nativeEncoder_) == AV_ERR_OK;
}

// 停止
bool AudioEncoder::stop() {
    return OH_AudioCodec_Stop(nativeEncoder_) == AV_ERR_OK;
}

// 接收输入数据
bool AudioEncoder::pushInputData(aki::ArrayBuffer buffer, bool isEnd) {
    // 编码器是异步的，我们不能直接把数据塞进去。
    // 而是先把数据存起来，等编码器的 OnInputBufferAvailable 回调来了，再把数据填进去。
    pendingInputBuffer_ = buffer;
    isInputStreamEnd_ = isEnd;
    return true;
}

// --- C回调与C++成员函数转换的“魔法”实现 ---

// 静态回调函数：当编码器需要输入数据时被触发
void AudioEncoder::OnInputBufferAvailable(OH_AVCodec* codec, uint32_t index, OH_AVBuffer* data, void* userData) {
    // 1. 把 userData 转回我们自己的 AudioEncoder 对象指针
    AudioEncoder* self = static_cast<AudioEncoder*>(userData);
    if (self) {
        // 2. 调用真正的成员函数来处理
        self->handleInputAvailable(index, data);
    }
}

// 成员函数：真正处理输入数据
void AudioEncoder::handleInputAvailable(uint32_t index, OH_AVBuffer* buffer) {
    if (isInputStreamEnd_) {
        // 如果是最后一帧，发送一个结束标记
        OH_AVCodecBufferAttr info = {0, 0, 0, AVCODEC_BUFFER_FLAGS_EOS};
        OH_AVBuffer_SetBufferAttr(buffer, &info);
        OH_AudioCodec_PushInputBuffer(nativeEncoder_, index);
        return;
    }

    if (pendingInputBuffer_.GetData() == nullptr || pendingInputBuffer_.GetLength() == 0) {
        // 如果JS还没给我们数据，就先不处理
        return;
    }
    
    // 把JS传来的数据拷贝到底层buffer里
    uint8_t* nativeBuf = OH_AVBuffer_GetAddr(buffer);
    size_t bufLen = OH_AVBuffer_GetCapacity(buffer);
    size_t copyLen = std::min(bufLen, pendingInputBuffer_.GetLength());
    
    memcpy(nativeBuf, pendingInputBuffer_.GetData(), copyLen);
    
    // 设置buffer信息
    OH_AVCodecBufferAttr info = {0, 0, (int32_t)copyLen, AVCODEC_BUFFER_FLAGS_NONE};
    OH_AVBuffer_SetBufferAttr(buffer, &info);
    
    // 推送给编码器
    OH_AudioCodec_PushInputBuffer(nativeEncoder_, index);
    
    // 清空待处理数据
    pendingInputBuffer_ = aki::ArrayBuffer(nullptr, 0); 
}


// 静态回调函数：当编码器产生输出数据时被触发
void AudioEncoder::OnOutputBufferAvailable(OH_AVCodec* codec, uint32_t index, OH_AVBuffer* data, void* userData) {
    // 同样的转换技巧
    AudioEncoder* self = static_cast<AudioEncoder*>(userData);
    if (self) {
        self->handleOutputAvailable(index, data);
    }
}

// 成员函数：真正处理输出数据
void AudioEncoder::handleOutputAvailable(uint32_t index, OH_AVBuffer* buffer) {
    if (onOutputAvailableCallback_) {
        // 获取编码后的数据和信息
        uint8_t* dataPtr = OH_AVBuffer_GetAddr(buffer);
        OH_AVCodecBufferAttr attr;
        OH_AVBuffer_GetBufferAttr(buffer, &attr);

        // 创建一个 aki::ArrayBuffer 来包装输出数据，传回给JS
        // 注意：这里是引用数据，没有拷贝，效率很高
        aki::ArrayBuffer outputBuffer(dataPtr, attr.size);

        // 把 attr 也包装成 JS 对象传回去
        aki::Value info = aki::Value::NewObject();
        info.Set("pts", (long long)attr.pts);
        info.Set("size", attr.size);
        info.Set("isKeyFrame", (bool)(attr.flags & AVCODEC_BUFFER_FLAGS_SYNC_FRAME));

        // 调用之前JS设置的回调函数！
        onOutputAvailableCallback_(outputBuffer, info);
    }
    
    // 释放底层输出buffer，让编码器可以继续使用
    OH_AudioCodec_FreeOutputBuffer(nativeEncoder_, index);
}

// 其他回调可以暂时为空
void AudioEncoder::OnError(OH_AVCodec* codec, int32_t errorCode, void* userData) {}
void AudioEncoder::OnOutputFormatChanged(OH_AVCodec* codec, OH_AVFormat* format, void* userData) {}