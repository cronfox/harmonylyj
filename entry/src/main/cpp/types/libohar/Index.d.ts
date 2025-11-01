/**
 * @file audio_manager.d.ts
 * @brief TypeScript declarations for the native audio manager addon.
 */

/**
 * Represents the role of an audio device.
 */
export enum DeviceRole {
  /**
   * Input role, such as a microphone.
   */
  INPUT = 1,
  /**
   * Output role, such as a speaker or headphones.
   */
  OUTPUT = 2,
}

/**
 * Represents the specific type of an audio device.
 * The values correspond to the native OH_AudioDevice_Type enum.
 */
export enum DeviceType {
  INVALID = 0,
  /** Built-in earpiece. */
  EARPIECE = 1,
  /** Built-in speaker. */
  SPEAKER = 2,
  /** Wired headset, a combination of earpieces and a microphone. */
  WIRED_HEADSET = 3,
  /** A pair of wired headphones. */
  WIRED_HEADPHONES = 4,
  /** Bluetooth device using Synchronous Connection-Oriented (SCO) link. */
  BLUETOOTH_SCO = 7,
  /** Bluetooth device using Advanced Audio Distribution Profile (A2DP). */
  BLUETOOTH_A2DP = 8,
  /** Built-in microphone. */
  MIC = 15,
  /** USB audio headset. */
  USB_HEADSET = 22,
  /** DisplayPort device. */
  DISPLAY_PORT = 23,
  /** Device for rerouting audio to remote devices. */
  REMOTE_CAST = 24,
  /** Generic USB audio device. */
  USB_DEVICE = 25,
  /** Accessory device, like a microphone on a remote control. */
  ACCESSORY = 26,
  /** HDMI, ARC, or eARC device. */
  HDMI = 27,
  /** Line-connected digital audio output, like S/PDIF. */
  LINE_DIGITAL = 28,
  /** Hearing aid device. */
  HEARING_AID = 30,
  /** NearLink device. */
  NEARLINK = 31,
  /** Default device type. */
  DEFAULT = 1000,
}

/**
 * Describes a single audio device.
 */
export interface AudioDevice {
  /**
   * The unique identifier for the device.
   */
  id: number;

  /**
   * The specific type of the device (e.g., Speaker, MIC).
   * @see DeviceType
   */
  type: DeviceType;

  /**
   * The role of the device (input or output).
   * @see DeviceRole
   */
  role: DeviceRole;

  /**
   * The user-friendly display name of the device.
   * e.g., "Built-in Mic", "Bose QC35 II"
   */
  name: string;

  /**
   * The hardware address of the device, such as a MAC address for Bluetooth devices.
   */
  address: string;
}

/**
 * Retrieves a list of all available audio recording (input) devices.
 *
 * @returns An array of AudioDevice objects, each representing a connected input device.
 *          Returns an empty array if no input devices are found.
 * @throws Will throw an error if the native module fails to get the device list.
 */
export function getRecorderAudioDevices(): AudioDevice[];