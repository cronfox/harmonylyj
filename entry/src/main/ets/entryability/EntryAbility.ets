

import UIAbility from '@ohos.app.ability.UIAbility';
import Window from '@ohos.window';
import AbilityConstant from '@ohos.app.ability.AbilityConstant';
import Want from '@ohos.app.ability.Want';
import common from '@ohos.app.ability.common'; // 新增导入
import { themeManager } from '../common/utils/ThemeManager';

export default class EntryAbility extends UIAbility {
  async onCreate(want: Want, launchParam: AbilityConstant.LaunchParam) {
    // 初始化主题管理器
    try {
      await themeManager.initializePreferences(this.context as common.Context);
      console.info('Theme manager initialized successfully');
    } catch (err) {
      console.error('Failed to initialize theme manager: ', err);
      // 即使初始化失败，也继续应用启动流程
    }

    console.info('EntryAbility onCreate');
    console.info('Want: ' + JSON.stringify(want));
    console.info('LaunchParam: ' + JSON.stringify(launchParam));
  }

  onDestroy() {
    // 应用销毁时执行清理操作
    console.info('EntryAbility onDestroy');
  }

  onWindowStageCreate(windowStage: Window.WindowStage) {
    // 设置主窗口
    console.info('EntryAbility onWindowStageCreate');

    windowStage.loadContent('pages/Index', (err, data) => {
      if (err.code) {
        console.error('Failed to load the content. Cause: ' + JSON.stringify(err));
        return;
      }
      console.info('Succeeded in loading the content. Data: ' + JSON.stringify(data));
    });
  }

  onWindowStageDestroy() {
    // 释放窗口资源
    console.info('EntryAbility onWindowStageDestroy');
  }

  onForeground() {
    // 应用切换到前台
    console.info('EntryAbility onForeground');
  }

  onBackground() {
    // 应用切换到后台
    console.info('EntryAbility onBackground');
  }
}