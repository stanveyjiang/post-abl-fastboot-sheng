[PcdsFixedAtBuild.common]
  gArmTokenSpaceGuid.PcdSystemMemorySize|0x300000000        # 12GB baseline (RamPartitionDxe probes full RAM)

  # N81A dual-DSI LCD
  gAndromedaPkgTokenSpaceGuid.PcdMipiFrameBufferWidth|3048
  gAndromedaPkgTokenSpaceGuid.PcdMipiFrameBufferHeight|2032

  # SMBIOS Info (Xiaomi Pad 6S Pro 12.4 / sheng)
  gAndromedaPkgTokenSpaceGuid.PcdSmbiosSystemBrand|"Xiaomi"
  gAndromedaPkgTokenSpaceGuid.PcdSmbiosSystemRetailSku|"24018RPACC"
  gAndromedaPkgTokenSpaceGuid.PcdSmbiosSystemRetailModel|"Xiaomi Pad 6S Pro 12.4"
  gAndromedaPkgTokenSpaceGuid.PcdSmbiosSystemModel|"Xiaomi Pad 6S Pro 12.4"
  gAndromedaPkgTokenSpaceGuid.PcdSmbiosBoardModel|"sheng"

  gAndromedaPkgTokenSpaceGuid.PcdABLProduct|"sheng"
  gAndromedaPkgTokenSpaceGuid.PcdPablLogFsWrites|FALSE
  gAndromedaPkgTokenSpaceGuid.PcdBootHwWdogGuard|FALSE
  gQcomTokenSpaceGuid.PcdPablNoAvbSupported|FALSE
  gQcomTokenSpaceGuid.PcdOemReportWifiOnlyNoImei|TRUE

[PcdsDynamicDefault.common]
  gEfiMdeModulePkgTokenSpaceGuid.PcdVideoHorizontalResolution|3048
  gEfiMdeModulePkgTokenSpaceGuid.PcdVideoVerticalResolution|2032
  gEfiMdeModulePkgTokenSpaceGuid.PcdSetupVideoHorizontalResolution|3048
  gEfiMdeModulePkgTokenSpaceGuid.PcdSetupVideoVerticalResolution|2032
  gEfiMdeModulePkgTokenSpaceGuid.PcdSetupConOutColumn|381  # 3048 / 8
  gEfiMdeModulePkgTokenSpaceGuid.PcdSetupConOutRow|106     # 2032 / 19
  gEfiMdeModulePkgTokenSpaceGuid.PcdConOutColumn|381       # 3048 / 8
  gEfiMdeModulePkgTokenSpaceGuid.PcdConOutRow|106          # 2032 / 19
