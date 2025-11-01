//
// Created on 2025/11/1.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#include "MediaMuxer.h"



MediaMuxer::MediaMuxer(int fd, int format){
    nativeMuxer_ = OH_AVMuxer_Create(fd, static_cast<OH_AVOutputFormat>(format));
    if(!nativeMuxer_){
        throw std::runtime_error("Failed create Muxer.");
    }
    
}

MediaMuxer::~MediaMuxer(){
    
}