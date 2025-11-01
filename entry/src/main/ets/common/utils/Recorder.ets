import { audio } from '@kit.AudioKit';
interface RecorderConfigInterface{
  streamInfo: audio.AudioStreamInfo,
  captureInfo: audio.AudioCapturerInfo
}
class AudioRecorder{
  audioCapturerOptions: RecorderConfigInterface;
  // 后续会改成cpp实现，但目前先用ArkTS AudioKit Mocking一个
  constructor(config?: RecorderConfigInterface) {
    this.audioCapturerOptions = {} as RecorderConfigInterface;
    if(config != undefined){
      this.audioCapturerOptions = config
    }else{
      this.audioCapturerOptions.streamInfo = {

        samplingRate: audio.AudioSamplingRate.SAMPLE_RATE_48000, // 采样率。
        channels: audio.AudioChannel.CHANNEL_2, // 通道。
        sampleFormat: audio.AudioSampleFormat.SAMPLE_FORMAT_S16LE, // 采样格式。
        encodingType: audio.AudioEncodingType.ENCODING_TYPE_RAW // 编码格式。
      }
      this.audioCapturerOptions.captureInfo = {
        source: audio.SourceType.SOURCE_TYPE_MIC,
        capturerFlags:0
      }
    }
  }
  start(){
    
  }
}