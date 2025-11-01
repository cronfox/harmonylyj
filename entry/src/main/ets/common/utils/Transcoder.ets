import { media } from '@kit.MediaKit';
import { BusinessError } from '@kit.BasicServicesKit';
import { common } from '@kit.AbilityKit';
import fs from '@ohos.file.fs';

interface TranscoderCallback{
  complete:VoidCallback,
  error:(err:BusinessError)=>void,
  progress: (progress: number) => void
}

class Transcoder{
  //这个应该也是cpp实现，但是同样用ArkTS MediaKit Mocking一个出来，快速跑通
  //部分参考AVTranscoderManager.ets 但进行了一定的定制化改造
  private avTranscoder: media.AVTranscoder | undefined = undefined
  private context: Context | undefined;
  private currentProgress: number = 0;
  constructor(context: Context | undefined) {
    if (context != undefined) {
      this.context = context;
    }
    if (!canIUse('SystemCapability.Multimedia.Media.AVTranscoder')) {
      throw new Error("AVTranscoder Unsupport")
    }
  }
  async init(){

  }

}