import preferences from '@ohos.data.preferences';
import common from '@ohos.app.ability.common'; // 导入 common 模块获取 Context 类型

//  定义主题模式对象的接口
interface ThemeModeMap {
  LIGHT: string;
  DARK: string;
  AUTO: string;
}

//  定义主题变更监听器类型
type ThemeChangeListener = (newTheme: string) => void;

export class ThemeManager {
  private static instance: ThemeManager;
  private preferences: preferences.Preferences | null = null;
  //  使用接口定义 THEME_MODE 的类型
  static readonly THEME_MODE: ThemeModeMap = {
    LIGHT: 'light',
    DARK: 'dark',
    AUTO: 'auto'
  };
  private currentMode: string = ThemeManager.THEME_MODE.LIGHT;
  //  为 listeners 数组明确定义类型
  private listeners: ThemeChangeListener[] = [];

  private constructor() {}

  public static getInstance(): ThemeManager {
    if (!ThemeManager.instance) {
      ThemeManager.instance = new ThemeManager();
    }
    return ThemeManager.instance;
  }

  //  修改参数类型为 common.Context
  async initializePreferences(context: common.Context): Promise<void> {
    try {
      this.preferences = await preferences.getPreferences(context, 'themePreferences');
      const savedTheme = await this.preferences.get('themeMode', ThemeManager.THEME_MODE.LIGHT);
      this.currentMode = savedTheme as string;
      console.info('ThemeManager initialized with mode: ' + this.currentMode);
    } catch (err) {
      console.error('Failed to initialize preferences: ', err);
    }
  }

  getCurrentMode(): string {
    return this.currentMode;
  }

  async setThemeMode(mode: string): Promise<void> {
    this.currentMode = mode;
    if (this.preferences) {
      try {
        await this.preferences.put('themeMode', mode);
        await this.preferences.flush();
        console.info('Theme mode saved: ' + mode);
      } catch (err) {
        console.error('Failed to save theme preference: ', err);
      }
    }
  }

  async toggleTheme(): Promise<string> {
    const newMode = this.currentMode === ThemeManager.THEME_MODE.LIGHT
      ? ThemeManager.THEME_MODE.DARK
      : ThemeManager.THEME_MODE.LIGHT;
    await this.setThemeMode(newMode);
    return newMode;
  }
}

export const themeManager = ThemeManager.getInstance();