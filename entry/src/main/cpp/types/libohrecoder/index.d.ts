// 定义支持多参数的接口
export interface AudioRecorder {
  start(
    callback: (buffer: ArrayBuffer) => void,
    config?: {      // 可选配置对象
      sampleRate?: number,
      sampleFormat?: SampleFormat,
      bufferSize?: number,
      performanceMode?: boolean
    }
  ): void;
  stop(): void;
}

export enum SampleFormat {
  /**
   * 8位有符号整型格式
   * 对应C语言int8_t类型
   */
  S8 = 0,

  /**
   * 16位有符号小端整型格式
   * 对应C语言int16_t类型（小端字节序）
   */
  S16LE = 1,

  /**
   * 24位有符号小端整型格式
   * 实际存储为32位，最低有效位对齐
   */
  S24LE = 2,

  /**
   * 32位有符号小端整型格式
   * 对应C语言int32_t类型（小端字节序）
   */
  S32LE = 3,

  /**
   * 32位浮点型格式
   * 符合IEEE 754单精度浮点标准
   */
  FLOAT32 = 4
}