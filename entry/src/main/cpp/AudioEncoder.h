// AudioEncoder.h
#include <aki/jsbind.h>
#include <multimedia/player_framework/native_avcodec_audiocodec.h>
using namespace std;
class AudioEncoder {
public:
    AudioEncoder(const std::string& mimeType);
    ~AudioEncoder();
    
    bool configure(aki::Value config);
    bool start();
    // 从 ArkTS 接收 ArrayBuffer
    bool pushInputData(aki::ArrayBuffer buffer, bool isEnd) ;
    void setOutputCallback(std::function<void(aki::ArrayBuffer, aki::Value)> callback);
    bool stop();
    bool release();

private:
    OH_AVCodec* nativeEncoder_ = nullptr; 
    
    // 用来存放JS传过来的回调函数，以便在C++内部调用
    std::function<void(aki::ArrayBuffer, aki::Value)> onOutputAvailableCallback_;

    // --- C回调与C++成员函数转换的“魔法”部分 ---
    // C API注册的回调函数必须是静态的(static)，因为它不懂C++的'this'
    static void OnError(OH_AVCodec* codec, int32_t errorCode, void* userData);
    static void OnOutputFormatChanged(OH_AVCodec* codec, OH_AVFormat* format, void* userData);
    static void OnInputBufferAvailable(OH_AVCodec* codec, uint32_t index, OH_AVBuffer* data, void* userData);
    static void OnOutputBufferAvailable(OH_AVCodec* codec, uint32_t index, OH_AVBuffer* data, void* userData);

    // 真正处理数据的C++成员函数
    void handleInputAvailable(uint32_t index, OH_AVBuffer* buffer);
    void handleOutputAvailable(uint32_t index, OH_AVBuffer* buffer);
    
    // 我们需要一个地方暂存待编码的数据
    aki::ArrayBuffer pendingInputBuffer_;
    bool isInputStreamEnd_ = false;

};