//有@Entry就有@Component，有@Component不一定有
import { router } from '@kit.ArkUI';

//页面入口
@Entry
  //自定义组件
@Component

  //结构体类似class
struct RecorderPage {
  //状态管理，私有的，出了结构体用不了
  @State currentTabIndex: number = 0; // 0:主页, 1:转换, 2:我的
  @State isRecording: boolean = false  // 是否正在录音
  @State isPaused: boolean = false     // 录音是否暂停
  @State recordTime: string = '00:00:00'  // 录音总时长
  @State timeMarks: string[] = []      // 记录的时间点列表
  @State frequencyData: number[] = []  // 频率数据
  @State filePath: string = ''
  private timerId: number | null = null
  private seconds: number = 0

  //渲染函数，描述UI的语句，每个结构体中只能有一个
  build() {
    //容器组件
    Column() {
      Tabs({
        index: this.currentTabIndex,
        barPosition: BarPosition.End
      }){
        // 主页（录音功能）
        TabContent() {
          Column() {
            // 录音计时器
            Text(this.recordTime)
            //设置文本大小
              .fontSize(70)
              //设置文本加粗
              .fontWeight(FontWeight.Bold)
              .margin({ bottom: 50 }) // 减小底部间距
              .textAlign(TextAlign.Center)
              //设置组件宽度
              .width('100%')
              //设置文本颜色
              .fontColor('#000000') // 使用fontColor设置文字颜色

            // 频率显示区域
            if (this.isRecording && !this.isPaused) {
              Column() {
                Text('')
                  .fontSize(16)
                  .fontWeight(FontWeight.Bold)
                  .margin({ bottom: 10 })
                  .fontColor('#000000')

                // 频率可视化 - 模拟音频波形
                Row() {
                  ForEach(this.frequencyData, (value: number, index: number) => {
                    Column() {
                      Column()
                        .width(4)
                        .height(value)
                        .backgroundColor('#FF0000')
                        .borderRadius(2)
                    }
                    .height(40)
                    .justifyContent(FlexAlign.End)
                    .margin({ right: 2 })
                  })
                }
                .width('90%')
                .height(50)
                .justifyContent(FlexAlign.Center)
                .alignItems(VerticalAlign.Bottom)
                .border({ width: 1, color: '#E0E0E0' })
                .borderRadius(8)
                .padding(10)
                .backgroundColor('#FFFFFF')
              }
              .width('100%')
              .margin({ bottom: 30 })
              .alignItems(HorizontalAlign.Center)
            }

            // 显示记录的时间点
            if (this.timeMarks.length > 0) {
              Column() {
                Text('已记录时间点:')
                  .fontSize(16)
                  .fontWeight(FontWeight.Bold)
                  .margin({ bottom: 10 })
                  .fontColor('#000000') // 使用fontColor设置文字颜色

                List() {
                  ForEach(this.timeMarks, (mark: string, index: number) => {
                    ListItem() {
                      Text(`${index + 1}. ${mark}`)
                        .fontSize(14)
                        .padding(5)
                        .fontColor('#000000') // 使用fontColor设置文字颜色
                    }
                  })
                }
                .width('80%')
                .height(120) // 减小List高度
              }
              .margin({ bottom: 50 }) // 减小底部间距
              .width('100%')
              .alignItems(HorizontalAlign.Center)
            }

            // 添加空白区域，使按钮下移
            Blank()
              .height(20)

            Column(){
              // 录音控制区域
              Row() {
                // 左侧按钮：记录时间点
                Button() {
                  Column() {
                    Image($r('app.media.layered_image'))
                      .width(20) // 图标变小
                      .height(20)
                  }
                  .width(25)
                  .height(25)
                  .justifyContent(FlexAlign.Center)
                }
                .onClick(() => {
                  if (this.isRecording && !this.isPaused) {
                    this.timeMarks.push(this.recordTime);
                    console.log(`记录时间点: ${this.recordTime}`);
                  }
                })
                .width(60) // 按钮变小
                .height(60)
                .borderRadius(30)
                .backgroundColor('#F0F0F0')
                .borderWidth(0)
                .opacity(this.isRecording ? 1 : 0.5)
                .enabled(this.isRecording)

                // 中间主按钮：开始/结束录音 - 变小
                Button() {
                  if (!this.isRecording) {
                    Column() {
                      Column()
                        .width(25) // 变小
                        .height(25)
                        .borderRadius(12.5)
                        .backgroundColor('#FFFFFF')
                    }
                    .width(70) // 变小
                    .height(70)
                    .justifyContent(FlexAlign.Center)
                    .alignItems(HorizontalAlign.Center)
                    .backgroundColor('#FF0000')
                    .borderRadius(35)
                  } else {
                    Column() {
                      Column()
                        .width(25) // 变小
                        .height(25)
                        .backgroundColor('#FFFFFF')
                    }
                    .width(70) // 变小
                    .height(70)
                    .justifyContent(FlexAlign.Center)
                    .alignItems(HorizontalAlign.Center)
                    .backgroundColor('#FF0000')
                    .borderRadius(35)
                  }
                }
                .onClick(() => {
                  if (!this.isRecording) {
                    this.startRecording()
                  } else {
                    this.stopRecording()
                  }
                })
                .width(70) // 变小
                .height(70)
                .borderRadius(35)
                .backgroundColor('transparent')
                .borderWidth(0)
                .margin({ left: 25, right: 25 })

                // 右侧按钮：暂停/继续录音
                Button() {
                  if (this.isPaused) {
                    Column() {
                      Column()
                        .width(0)
                        .height(0)
                        .borderWidth({ top: 8, right: 0, bottom: 8, left: 16 }) // 变小
                        .borderColor({
                          top: 'transparent',
                          right: 'transparent',
                          bottom: 'transparent',
                          left: '#000000'
                        })
                    }
                    .width(16) // 变小
                    .height(16)
                    .justifyContent(FlexAlign.Center)
                    .alignItems(HorizontalAlign.Center)
                  } else {
                    Column() {
                      Row() {
                        Column()
                          .width(4) // 变小
                          .height(12) // 变小
                          .backgroundColor('#000000')
                          .margin({ right: 2 })
                        Column()
                          .width(4) // 变小
                          .height(12) // 变小
                          .backgroundColor('#000000')
                          .margin({ left: 2 })
                      }
                      .width(16) // 变小
                      .height(16)
                      .justifyContent(FlexAlign.Center)
                      .alignItems(VerticalAlign.Center)
                    }
                  }
                }
                .onClick(() => {
                  if (this.isRecording) {
                    this.isPaused = !this.isPaused;
                    if (this.isPaused) {
                      this.stopTimer();
                      console.log('录音已暂停');
                    } else {
                      this.startTimer();
                      console.log('录音继续');
                    }
                  }
                })
                .width(60) // 变小
                .height(60)
                .borderRadius(30)
                .backgroundColor('#F0F0F0')
                .borderWidth(0)
                .opacity(this.isRecording ? 1 : 0.5)
                .enabled(this.isRecording)
              }
              .width('100%')
              .backgroundColor('#ffffffff')
              .borderRadius(60) // 变小
              .justifyContent(FlexAlign.SpaceBetween)
              .padding(10)
            }
            .margin('auto')

            // 进度条
            Slider({
              value: 0,
              min: 0,
              max: 100,
              step: 1
            })
              .width('80%')
              .margin({ top: 20, bottom: 20 }) // 增加上下间距
              .blockColor('#FF0000')
              .trackColor('#E0E0E0')
              .selectedColor('#FF0000')
          }
          .width('100%')
          .height('100%')
          .padding(20)
          .backgroundColor('#F5F5F5')
        }
        .tabBar('主页')

        // 转换页面
        TabContent() {
          Column() {
            Text('转换功能')
              .fontSize(30)
              .fontWeight(FontWeight.Bold)
              .margin({ top: 50 })
              .fontColor('#000000') // 使用fontColor设置文字颜色

            Text('这里可以添加音频转换相关功能')
              .fontSize(16)
              .margin({ top: 20 })
              .fontColor('#666666') // 使用fontColor设置文字颜色

            Button('开始转换')
              .margin({ top: 50 })
              .width(200)
              .height(50)
              .backgroundColor('#007AFF')
              .onClick(() => {
                console.log('开始转换音频')
              })
          }
          .width('100%')
          .height('100%')
          .backgroundColor('#F5F5F5')

        }
        .tabBar('转换')

        // 我的页面
        TabContent() {
          Column() {

            Text('登陆')
              .fontSize(30)
              .fontWeight(FontWeight.Bold)
              .fontColor('#000000') // 使用fontColor设置文字颜色
              .height("20%")

            Button() {
              Image($r('app.media.defaultavatar'))
                .width(100)
                .height(100)
                .objectFit(ImageFit.Contain)
                .borderRadius(50) // 关键：宽度的一半，实现正圆形
            }
            // 去除按钮默认样式，避免影响圆形显示
            .backgroundColor(Color.Transparent)
            .borderWidth(0)
            .onClick(() => {
              router.pushUrl({
                url:'pages/log in'
              })
            })
            .width('100%')

            Button('我的录音')
              .margin({ top: 50 })
              .width(200)
              .height(50)
              .backgroundColor('#007AFF')
              .onClick(() => {
                console.log('查看我的录音')
              })

            Button('设置')
              .margin({ top: 20 })
              .width(200)
              .height(50)
              .backgroundColor('#007AFF')
              .onClick(() => {
                console.log('打开设置页面')
              })
          }
          .width('100%')
          .height('100%')
          .backgroundColor('#F5F5F5')
        }
        .tabBar('我的')
      }
      .onChange((index: number) => {
        this.currentTabIndex = index;
        if (this.isRecording) {
          this.stopRecording();
        }
      })
    }
    .width('100%')
    .height('100%')
  }

  stopRecording() {
    this.isRecording = false;
    this.isPaused = false;
    this.stopTimer();
    console.log(`录音已停止，总时长: ${this.recordTime}`);
    console.log('记录的时间点:', this.timeMarks);
  }

  startRecording() {
    this.isRecording = true;
    this.isPaused = false;
    this.seconds = 0;
    this.timeMarks = [];
    this.frequencyData = this.generateInitialFrequencyData(); // 初始化频率数据
    this.updateRecordTime();
    this.startTimer();
    console.log('开始录音');
  }

  startTimer() {
    if (this.timerId === null) {
      this.timerId = setInterval(() => {
        if (!this.isPaused && this.isRecording) {
          this.seconds++;
          this.updateRecordTime();
          // 更新频率数据（模拟）
          this.updateFrequencyData();
        }
      }, 1000);
    }
  }

  stopTimer() {
    if (this.timerId !== null) {
      clearInterval(this.timerId);
      this.timerId = null;
    }
  }

  updateRecordTime() {
    const hours = Math.floor(this.seconds / 3600).toString().padStart(2, '0');
    const minutes = Math.floor((this.seconds % 3600) / 60).toString().padStart(2, '0');
    const seconds = Math.floor(this.seconds % 60).toString().padStart(2, '0');
    this.recordTime = `${hours}:${minutes}:${seconds}`;
  }

  // 生成初始频率数据
  generateInitialFrequencyData(): number[] {
    let data: number[] = [];
    for (let i = 0; i < 20; i++) {
      data.push(Math.random() * 20 + 5); // 初始高度在5-25之间
    }
    return data;
  }

  // 更新频率数据（模拟音频频率变化）
  updateFrequencyData() {
    let newData = [...this.frequencyData];
    // 移除第一个数据，在末尾添加新数据
    newData.shift();
    newData.push(Math.random() * 30 + 5); // 新高度在5-35之间

    this.frequencyData = newData;
  }
}