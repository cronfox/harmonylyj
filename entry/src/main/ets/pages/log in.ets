@Entry
@Component
struct LogPage { // 组件名规范为驼峰式，避免小写开头+空格
  build() {
    Column() {
      // 头像区域实现（直接使用Image组件样式）
      Image($r('app.media.defaultavatar'))
        .width(120)
        .height(120)
        // 设置统一圆角
        .borderRadius(20)
        // 必须添加溢出裁剪
        .clip(true)
        // 边框样式设置
        .margin({ bottom: 50 })
        .border({
          width: 2,
          color: Color.Blue,
          style: BorderStyle.Solid
        })
        .border({ width: 0 })  // 强制清除默认边框样式

      Column(){
        Button('华为账号登陆')
          .width(300)
          .height(40)
          .backgroundColor('#ffe23737')
          .onClick(() => {
            console.log('查看我的录音')
          })
      }
    }
    .width('100%')
    .height('40%')
    .alignItems(HorizontalAlign.Center)
    .justifyContent(FlexAlign.Center)
  }
}