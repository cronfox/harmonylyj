//
// Created on 2025/11/1.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef LYJ_MEDIAMUXER_H
#define LYJ_MEDIAMUXER_H

// MediaMuxer.h
#include <aki/jsbind.h>
#include <multimedia/player_framework/native_avmuxer.h>
#include <multimedia/player_framework/native_avcodec_base.h>
#include <multimedia/player_framework/native_avformat.h>
#include <multimedia/player_framework/native_avbuffer.h>
#include <fcntl.h>
using namespace std;
class MediaMuxer {
public:
    // fd 是文件描述符，从 ArkTS 传入
    MediaMuxer(int fd, int format);
    ~MediaMuxer();

    // trackFormat 是一个 JSObject
    int addTrack(aki::Value trackFormat);
    bool start();
    // 写入编码后的数据
    bool writeSample(int trackIndex, aki::ArrayBuffer sample, aki::Value info);
    bool stop();

private:
    OH_AVMuxer* nativeMuxer_ = nullptr;
};


#endif //LYJ_MEDIAMUXER_H
