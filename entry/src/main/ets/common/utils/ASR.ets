import { speechRecognizer } from '@kit.CoreSpeechKit';
class ASR{
  private engine: speechRecognizer.SpeechRecognitionEngine|undefined
  constructor() {

  }
  async initEngine(config:speechRecognizer.CreateEngineParams){
    this.engine = await speechRecognizer.createEngine(config)
  }
}