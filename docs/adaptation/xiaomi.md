# 小米（Xiaomi）设备适配速查

[返回 README](../../README.md) | [平台适配与底层补丁](../platform-adaptation.md) | [新设备适配完整指南](new-device-guide.md)

本文档汇总高通平台小米设备的 PABL-FB 适配要点，以及已建档机型：

- Xiaomi 15（`sm8750/xiaomi-dada`）
- Xiaomi 15 Pro（`sm8750/xiaomi-haotian`）
- Xiaomi 15 Ultra（`sm8750/xiaomi-xuanyuan`）
- Redmi K90 Ultra（`sm8750/xiaomi-warsaw`）
- Redmi K90（`sm8750/xiaomi-annibale`）
- Redmi Turbo 4 Pro（`sm8735/xiaomi-onyx`）
- Xiaomi Pad 8 Pro（`sm8750/xiaomi-piano`）
- Xiaomi 12S（`sm8475/xiaomi-mayfly`）

的硬件规格、内存窗口、Post-ABL DXE 兼容性补丁细节、OTA 映射与验证清单。

## 已建档机型

除平板设备 Xiaomi Pad 8 Pro（`sm8750/xiaomi-piano`，保持默认 `0`）外，以下全部小米手机机型均已启用 `PcdPablTopSafeAreaPx = 120` 顶部安全区（`verify.top_safe_area_px: 120`）以规避居中挖孔摄像头。

- `sm8750/xiaomi-haotian`（Xiaomi 15 Pro / `haotian` / 内部代号 `O2`，SM8750 / `PakalaPkg`）：
  - 锁定 HyperOS `OS3.0.3.0.WOBCNXM`（Android 16）单一原厂固件基线提取构建并在 HyperOS 4（`OS4.0.5.0.XOBCN`）真机上完成实测验证。
  - 已实现：
    - 通过 PABL-FB 启动
    - NO_AVB 内核引导（集成 `OemPlatformLibXiaomi` 厂商扩展）
    - FBE 用户数据解密
    - 在保留用户数据的前提下自由切换有 PABL 与无 PABL 状态。
    - `1440x3200` LTPO CMD 模式屏幕适配
    - 开源 `AndromedaPkg/Driver/FontDxe/FontDxe.inf`
    - 36 字节开源 `ACPI/DSDT.aml` 头部桩
    - `HWFence Shmem` 内存隔离
    - 8 个 Post-ABL DXE 二进制补丁（含 `EXFG` 只读 I2C 外置电量计支持）
    - BootImg v4 输出。
- `sm8750/xiaomi-xuanyuan`（Xiaomi 15 Ultra / `xuanyuan` / 内部代号 `O1`，型号 `25010PN30C` / `25019PNF3C`，SM8750 / `PakalaPkg`）：
  - 锁定 HyperOS 4 `OS4.0.5.0.XOACNXM` 单一原厂固件基线提取构建，已在同版本真机上完成实测验证。
  - 已实现：
    - `1440x3200` LTPO CMD 模式屏幕适配（`Panel_O1_42_02_0a_ltpo_dsc_cmd.xml` 与 `Panel_O1_38_0c_0b_ltpo_dsc_cmd.xml`）
    - 开源 `AndromedaPkg/Driver/FontDxe/FontDxe.inf`
    - 36 字节开源 `ACPI/DSDT.aml` 头部桩
    - `HWFence Shmem` 内存隔离
    - 针对 `OS4.0.5.0.XOACNXM` 独立定位的 8 个 Post-ABL DXE 补丁
    - 省略 `GlinkDxe` 与 `QRKSDxe`
    - 零空洞 `xbmeta_a` / `qvmfw_a` / `qvmfw_b` 布局
    - BootImg v4 输出
    - 实机已通过 PABL-FB v3.1 + 尾随 GKI 的 `NO_AVB GREEN / Locked` 启动、清除数据后的 FBE 初始化及正常重启复验（`ro.boot.verifiedbootstate=green`、`ro.boot.vbmeta.device_state=locked`、`ro.crypto.state=encrypted`）。
  - 运行环境与注意事项：
    - 启动 `NO_AVB` 需配对 4.0.4.0 官方线刷包中的官方签名 `abl.elf`（SHA-256 `77464fdc...`，仍保留 `LoadImageAndAuthVB1` / `NO_AVB` 路径）
    - `OS4.0.5.0.XOACNXM` 自带的 `images/abl.img`（SHA-256 `9bad5945...`）已移除该路径并强制 AVB2，单独刷入只会进入官方 Fastboot 并可能将活动槽标记为不可启动
    - 当前真机搭配原机 4.0.5.0 XBL 未替换，未触发 ARB 回滚拒绝；其他设备在升级过更高 ARB 的 XBL 上使用前应先核对 abl/xbl 的 ARB 限制。
- `sm8750/xiaomi-dada`（Xiaomi 15 / `dada` / 内部代号 `O3`，SM8750 / `PakalaPkg`）：
  - 锁定 HyperOS 4 `OS4.0.5.0.XOCCNXM`（Android 17）单一原厂固件基线提取构建，已在 `OS4.0.5.0.XOCCNXM`（`24129PN74C`）真机上完成全流程实测验证。
  - 已实现：
    - 通过 `fastboot boot` 与冷启动进入 PABL-FB 菜单
    - USB Fastboot
    - `EXFG` 电量读取
    - `noavb-orange` 保数据切换
    - 回锁 `RPMB locked` + `noavb-green` 冷启动（`fastboot oem verify-oem-rot` 返回 `PASS`、`/proc/bootconfig` 整链 VBH 与原厂完全一致）
    - `pabl_ota_bridge` 零空洞更名布局基线导入
    - `1200x2670` LTPO CMD 模式屏幕适配（`Panel_O3_*` 与 `sprconfig_o3_*`）
    - 开源 `AndromedaPkg/Driver/FontDxe/FontDxe.inf`
    - 36 字节开源 `ACPI/DSDT.aml` 头部桩
    - `HWFence Shmem` 内存隔离
    - 针对 `OS4.0.5.0.XOCCNXM` 驱动重新定位的 8 个 Post-ABL DXE 补丁
    - `OemPlatformLibXiaomi` 厂商扩展
    - 零配置 `android_ota` 更名分区映射
    - BootImg v4 输出。
  - 运行环境与注意事项：
    - 运行 `NO_AVB` 需将 `OS4.0.5.0.XOCCNXM` 自带 `abl_a`（`2026-11-01` 补丁，已硬编码返回 `AVB2`）更换为官方签名 `2026-01-30` 版 `abl.img`（`2026-01-01` 补丁，`ARB=0`；`xbl_a` 非签名区 0 差异无需刷写）。
- `sm8750/xiaomi-warsaw`（Redmi K90 Ultra / `warsaw` / 型号 `M332BF`，SM8750 / `PakalaPkg`）：
  - 锁定 HyperOS `OS4.0.8.0.XHPCNXM`（Android 17）单一原厂固件基线提取构建与静态校验，并附设备所有者提供的 PABL-FB 与 Android OTA Bridge 实机运行照片（照片对应构建版本见下文）。
  - 已实现：
    - 按 `haotian` 的 NO_AVB 适配流程完成（`supports_no_avb` 保持启用、`has_xiaomi_miproduct_noavb_patch=true`、不加载 `GlinkDxe` 与 `QRKSDxe`、不跳过 `TzDxeLA`/TA 加载）
    - 配合 NO_AVB 零空洞更名分区表使用（`xbmeta_a` / `qvmfw_a` / `qvmfw_b`）
    - `1280x2772` LTPO CMD 模式屏幕适配（原厂 `Panel_P12X_42_02_0a_dsc_cmd.xml`，原厂 `uefi.elf` 同时保留 `Panel_P11_*` 与 `Panel_P12X_*`）
    - 开源 `AndromedaPkg/Driver/FontDxe/FontDxe.inf`
    - 36 字节开源 `ACPI/DSDT.aml` 头部桩
    - 8 个 warsaw Post-ABL DXE 补丁
    - `OemPlatformLibXiaomi` 厂商扩展
    - 零配置 `android_ota` 更名分区映射
    - BootImg v4 输出。
  - 运行环境与注意事项：
    - 运行环境必须使用 3.0.302.0 版本的 ABL 和 XBL。
    - `dtbo` 中 `qcom,dsi-default-panel` 指向通用 `nt37801_wqhd_plus_vid`，而 `xiaomi,panel-id='P12X B'`、`Panel_P12X` XML 与触摸 `1280x2772` 均指向 P12X，当前按 P12X 适配；实机运行照片已确认该适配下菜单显示正常，`dtbo` 默认面板指针与最终点亮面板仍建议结合日志复核。
- `sm8750/xiaomi-annibale`（Redmi K90 / `annibale` / 内部代号 `P11` / 型号 `2510DRK44C`，SM8750 / `PakalaPkg`）：
  - 锁定 HyperOS `OS4.0.7.0.XPKCNXM`（Android 17）单一原厂固件基线（设备所有者 A 槽只读提取）构建，已由设备所有者刷入实机验证。
  - 已实现：
    - PABL-FB 菜单正常启动
    - 配合零空洞更名分区表（`xbmeta_a` / `qvmfw_a` / `qvmfw_b`）与尾随内核成功引导 Android 并正常使用
    - `1156x2510` CMD 模式屏幕适配（原厂 `Panel_P11_42_0d_0a_dsc_cmd.xml`）
    - 开源 `AndromedaPkg/Driver/FontDxe/FontDxe.inf`
    - 36 字节开源 `ACPI/DSDT.aml` 头部桩
    - `HWFence Shmem` 内存隔离（`xbl_config` 内存映射与 `warsaw`/`dada` 一致）
    - 8 个 Post-ABL DXE 补丁（含 `EXFG` 只读 I2C 外置电量计支持）
    - `OemPlatformLibXiaomi` 厂商扩展
    - 零配置 `android_ota` 更名分区映射
    - BootImg v4 输出。
- `sm8750/xiaomi-piano`（Xiaomi Pad 8 Pro / `piano` / 内部代号 `P81` / 型号 `25091RP04C`、`25091RP04G`，SM8750 / `PakalaPkg`）：
  - 锁定 HyperOS 4 `OS4.0.5.0.XPYCNXM`（Android 17）单一原厂固件基线提取构建并通过编译与静态校验。
  - 已实现：
    - `3200x2136` dual-DSI DSC 视频模式屏幕适配（原厂 `Panel_P81_35_02_0b_dualdsi_dsc_vid.xml`、`Panel_P81_42_02_0a_dualdsi_dsc_vid.xml`）
    - 开源 `AndromedaPkg/Driver/FontDxe/FontDxe.inf`
    - 36 字节开源 `ACPI/DSDT.aml` 头部桩
    - `HWFence Shmem` 内存隔离
    - 8 个 Post-ABL DXE 二进制补丁（含 `EXFG` 只读 I2C 外置电量计支持）
    - `OemPlatformLibXiaomi` 厂商扩展
    - `PcdOemReportWifiOnlyNoImei=TRUE`（Wi-Fi 平板、无基带）
    - BootImg v4 输出。
  - 验证状态：
    - 设备所有者已在早期 v2.x 构建（配合 NO_AVB 分区表与尾随内核）实机启动 Android 并取得 KernelSU root；本基线配置已完成编译与静态校验，最终镜像待实机复核。
- `sm8735/xiaomi-onyx`（Redmi Turbo 4 Pro / `onyx` / 型号 `25053RT47C`，SM8735 / `PakalaPkg`（`silicon: Sm8750`））：
  - 锁定 HyperOS `OS4.0.4.0.XOLCNXM`（Android 17）单一原厂固件基线提取构建，并已在真机完成实测验证（详见下文专项说明）。
  - 已实现：
    - 配合零空洞更名分区表（`xbmeta_a` / `qvmfw_a` / `qvmfw_b`）启动 PABL-FB
    - `OS4.0.4.0` 官方系统与基于其底层的 `OS4.0.100.2` 移植包均可引导进入 Android（清数据后默认 GREEN 模式与 `noavb-orange` 模式均正常）
    - 全量 OTA（A→B）与尾随内核刷写实测通过
    - `1280x2772` AMOLED DSC VID 模式屏幕适配（原厂 `Panel_O10U_42_02_0a` / `Panel_O10U_42_02_0b`）
    - 开源 `AndromedaPkg/Driver/FontDxe/FontDxe.inf`
    - 36 字节开源 `ACPI/DSDT.aml` 头部桩
    - 8 个针对 `OS4.0.4.0.XOLCNXM` 驱动重新定位的 Post-ABL DXE 补丁（含只读 `EXFG` 电量计与 `PmicDxe` 跳板）
    - `OemPlatformLibXiaomi` 厂商扩展
    - Tuna SoC DTB 校验
    - BootImg v4 输出。
  - 运行环境与注意事项：
    - 启动 `NO_AVB` 需配对取自 `OS3.0.11.0.WOLCNXM`（bootloader `3.0.306.0`）的旧版 `abl`（仅需 `abl`，无需 `xbl`）。
- `sm8475/xiaomi-mayfly`（Xiaomi 12S / `mayfly` / 内部代号 `L3S`，SM8475 / Cape / `WaipioPkg`）：
  - 锁定 `FACTORY-MAYFLY-22.06.22_12.0` 单一工厂固件基线提取构建并在 HyperOS `OS3.0.3.0.VLTCNXM` 真机上完成全功能实测验证。
  - 已实现：
    - PABL-FB 菜单引导
    - Super 健康检查（可配置 `PcdPablSuperRequiredPartitions`）
    - PM8350B QBG 实时电池电压显示（无 `EXFG` / 免 `ProjectInfoDxe` 的原生只读 SPMI QBG 电量采样）
    - 非 NO_AVB RPMB 隐藏与拦截（`PcdPablNoAvbSupported = FALSE`，通过补丁跳过 Post-ABL 下的 TZ/TA 加载并彻底关掉 RPMB 读写与信息展示）
    - AVB2 透传尾随引导进入 Android（用于引导无 AVB 签名的宽容内核及 DSU 测试）
    - `1080x2400` AMOLED CMD 模式屏幕适配
    - 开源 `AndromedaPkg/Driver/FontDxe/FontDxe.inf`
    - 36 字节开源 `ACPI/DSDT.aml` 头部桩
    - 8 个 Post-ABL DXE 二进制补丁
    - BootImg v4 输出。
  - 平台差异：
    - 项目首台非 NO_AVB 机型的参考实现；无 `DATAEXT`、`init_boot`、`pvmfw`、`system_dlkm` 分区。

## sheng

Xiaomi Pad 6S Pro 12.4（`24018RPACC`，12 GB / 256 GB）的 `sm8550/xiaomi-sheng` 档案支持原厂镜像提取、静态检查和独立的 FD 试编译。`extraction_only` 将其排除在普通构建列表和批量构建之外。尚未验证 Post-ABL 外设二次初始化、显示、供电和 USB 行为，未启用 NO_AVB 或自动更新。请勿用于刷机。

以 `OS4.0.4.0.XNXCNXM` 的解包目录为输入，目录中需包含 `uefi.img` 和 `vendor_boot.img`。在仓库根目录运行以下命令。

```powershell
python scripts/extract_dxe.py --device sm8550/xiaomi-sheng --firmware <解包目录>
python scripts/verify_rebuilt_images.py --device-spec sm8550/xiaomi-sheng --extracted-only
python scripts/verify_rebuilt_images.py --device-spec sm8550/xiaomi-sheng --extracted-only --sheng-uefi <解包目录>/uefi.img
```

- 完整 `uefi.img` 的 SHA-256 为 `250034aae121b30c2f3e1150158181bf1902af71098205a389981cd07c32c4b2`。提取器先剔除 ELF 段尾的全零填充，档案中的 `uefi_elf_sha256` 对应剔除后的文件。
- 原厂 Boot 和 Vendor Boot 均为 v4，页大小为 4096 字节。实机 `ro.boot.dtb_idx=6` 对应 `vendor_boot.img` 中从零编号的第七份 DTB（`Qualcomm Technologies, Inc. KalamaP v2 SoC`）。应用覆盖后，实机显示的型号为 `Qualcomm Technologies, Inc. 8550 sheng`。
- 两份 N81A 面板 XML 均为 3048×2032。提取缓存包含 64 个未改动的原厂驱动和 54 个资源文件（含外层 `uefiplat.cfg`）。覆盖层使用开源 FontDxe 和仓库现有的 Pakala SEC 协议查找库，平台构建脚本、ACPI 和 FDT 引用沿用锁定的 Kailua 上游。
- 实机 `adspslpi` 的范围为 `[0x9EA00000, 0xA3080000)`，与原厂 Demura 前 6 MiB 重合。覆盖层将交集单独列为不可缓存的保留内存，余下 Demura 保持原属性。该处理仍需运行时验证。

### 实机设备树核对

第三方内核样机的活动槽为 B，`vendor_boot_b` 与基线整包中的镜像 SHA-256 一致。`dtbo_b` 的整分区摘要不同，但表头及 `total_size` 指定的前 14,726,354 字节与原厂一致，SHA-256 为 `12b162748d841f7a822ea33d5b2a4389dcbdf4179aa38b3aa1804c81f1013f77`。表外差异原因待查。

- `ro.boot.dtbo_idx=47` 对应原厂 sheng 覆盖。实机 `splash_region` 从 `0xB8000000` 开始，长度为 `0x02B00000`。按 SimpleFbDxe 的每像素 4 字节计算，3048 × 2032 单帧需要 24,774,144 字节。实际扫描行跨度待验证。
- 第 47 项和实机的 `demura_region_0`、`demura_region_1` 均为零范围。`dump_display_region` 为 `[0xA4A80000, 0xA4A80800)`。基础 DTB 中的 `demura_heap_region` 使用动态分配。
- Android 的 `ramoops@0xa7000000` 与启动阶段的 `FD Reserved I` 共用 `[0xA7000000, 0xA7400000)`。评估跨重启日志时需考虑启动阶段对这段内存的使用。
- 实机存在 `logfs`。sheng 设置 `PcdPablLogFsWrites=FALSE`，不编入 BootLib 的本次及上次启动日志落盘实现，保留内存日志。成品校验检查 LinuxLoader 不含对应文件名和日志头。这不限制原厂 DXE 或其他分区写入，不能视为整机只读。
- 当前内存表不声明 `Kernel Log`。单独规划日志区前，不要将上述地址作为 PABL 日志区。可选的 `--sheng-uefi` 先核对原厂 ELF 摘要，再验证 XBLCore TE（`0xA7001F38`）、SchedIntf（`0xA703A948`）和 SecDtb（`0xA703A0C8`）。检查仅针对磁盘镜像，无法确认 ABL 交接时内存仍完整。
- 实机 UDC 为 `a600000.dwc3`，与原厂基础 DTB 和平台 USB 映射的基址一致。USB 枚举和供电行为待实机验证。

静态检查还会核对 `APRIORI.inc` 中的 87 个启动模块是否唯一且均在 FvMain 中声明。64 个原厂驱动中，`ParserDxe`、`PsStateDxe`、`SerialPortDxe` 仅列入打包清单，不在优先调度清单中。

`EXTRACTION CHECKS PASSED` 仅表示本地提取缓存与档案、覆盖层静态检查通过。此阶段没有验证成品镜像、运行时依赖或实际调度顺序。

### GitHub Actions 预检

推送到 `main` 且变更 KailuaPkg、sheng 设备配置、BootLib 的 `LinuxLoaderLib.c`、`scripts/build_device.sh`、`scripts/verify_rebuilt_images.py` 或预检工作流时，`compile-maps` 使用锁定上游头文件，将内存表和配置表编译成 AArch64 目标文件。

在上面的提取命令末尾加 `--export-seed output/seeds/sm8550-xiaomi-sheng.tar.xz`，将生成的未加密归档仅放在私有种子仓库的 Release 中。工作流固定校验该归档的 SHA-256，重新打包或更换基线后需核对并更新摘要。

默认仓库为 `<owner>/post-abl-fastboot-seeds`，标签为 `seeds-v1`，可用变量 `FW_SEED_REPO` 和 `FW_SEED_TAG` 覆盖。在源码仓库配置仅对种子仓库具有 Contents 只读权限的 Secret `FW_SEED_GH_TOKEN`。在 Actions 中选择 `Sheng firmware preflight`，从 `main` 手动运行即可检查种子和覆盖层。

勾选 `build_fd` 或在满足上述路径条件的推送末次提交说明中加入 `[sheng-edk2]`，可在种子检查后调用 `bash scripts/build_device.sh --device sm8550/xiaomi-sheng --clean --sheng-fd-check`。该模式干净编译，检查 `SM8550_EFI.fd` 与 BootShim 预留的 4 MiB 是否一致，然后打包 Boot v4 并调用 `verify_rebuilt_images.py` 检查临时产物。工作流仅保留日志，实机启动仍待验证。

显示链路测试使用 Actions 手动输入 `build_probe`。执行前在源码仓库设置 Secret `SHENG_PROBE_ARTIFACT_KEY`（自行生成高熵口令并妥善保存）。探针在 `LinuxLoader` 入口尝试用 GOP 绘制红绿蓝三条色带，然后等待并请求冷重启。此路径位于块设备连接、misc 读取和普通启动之前。工作流先校验探针标记，再只上传 AES-256-CBC/PBKDF2 加密的镜像附件，保留 3 天；SHA-256 写入 Actions 摘要。下载 `.enc` 后在本地用同一口令解密：

```sh
openssl enc -d -aes-256-cbc -pbkdf2 -iter 250000 \
  -pass env:SHENG_PROBE_ARTIFACT_KEY \
  -in sheng-display-probe.img.enc -out sheng-display-probe.img
```

先将保存的口令放入当前 shell 环境变量 `SHENG_PROBE_ARTIFACT_KEY`，避免把口令直接写进命令历史。

普通完整预检会额外运行 `--sheng-display-probe` 干净构建，分别验证普通版和探针版，不导出附件，无需附件口令。探针不包含常规 Fastboot 菜单路径，不能用于日常启动。更早的原厂 DXE 行为和冷重启是否成功仍需验证，不能保证全程只读。禁止刷入分区。

GOP readback v3 遍历 GOP 句柄，找到首个地址、容量、尺寸与行跨度满足要求的接口后绘制色带，并读回各色带中心像素。没有可获取的 GOP 等 15 秒，接口或参数不符等 2 秒，绘制或回读失败等 20 秒，三点 RGB 均匹配等 6 秒。只用 fastboot boot 临时启动，记录回车至首次小米 Logo 的时间，另计下载、初始化及重启耗时。看门狗可能提前复位，不能仅凭时长断言执行到哪个模块；回读成功也不代表面板已显示。

v4 在 PrePi 解压首个固件卷成功后、加载 DXE Core 前请求延迟 7 秒。v5 移除此延迟，改在 SimpleFbDxe 入口查询显示内存前调用 Stall 等待 7 秒。两者都保留 v3 的 GOP 逻辑，普通构建不启用延迟。若 v5 相对 v3 仍多约 7 秒，支持已进入显示驱动，但不证明 GOP 注册成功或 LinuxLoader 已运行；若总时长回到 v3 水平，还要考虑固定超时或 Stall 未生效。

v6 在 RamPartitionDxe 读取内存分区前等待 4 秒，在 SimpleFbDxe 入口等待 7 秒，两处均使用 MicroSecondDelay。与 v3 相比，额外约 4 秒支持已进入内存驱动，额外约 11 秒支持两个检查点均执行；若只多约 7 秒，也要考虑前一驱动未执行或计时无效。固定超时可能遮蔽延迟，不能只凭时间定位具体故障驱动。

v7 将 4 秒检查点移至 RamPartitionDxe 主路径返回前，提前返回时不等待。7 秒检查点改为仅探针版打包的 PreClockProbe，紧邻 ClockDxe 之前。额外约 4 秒支持内存驱动走到末尾，额外约 11 秒支持两个检查点都执行，不代表 ClockDxe 已经启动。普通版保留原有 87 项 APRIORI 顺序。

v8 保留内存驱动末尾的 4 秒等待，将 7 秒检查点移到 ClockDxe 紧后。若相对 v7 缩短约 7 秒，优先排查 ClockDxe 调度及计时源变化；若时长相近，支持调度已越过该位置，不能证明驱动初始化成功。

v9 移除 RAM 和时钟检查点，在 SPMIDxe、UFSDxe、QcomChargerDxeLA 后各插入一个独立的 4 秒等待。若按 APRIORI 顺序连续执行且无其他超时，基线约 11 秒时，约 11、15、19、23 秒分别对应 0、1、2、3 个检查点。时长只能估计执行了几个检查点，不能排除跳过模块，也不证明前一个驱动成功初始化。

v10 将三个 4 秒检查点放在 ScmDxeCompat 后、SPMIDxe 紧前和紧后。以 11 秒为基线，若连续按序执行，约 15 秒支持已越过 SCM 位置，约 19 秒支持已到 SPMI 前，约 23 秒支持已越过 SPMI 位置。计时结果本身不能证明某个驱动出错。

历史对照：`python scripts/sheng_entry_probe.py` 仅接受首测版（限定 SHA-256），在 BootShim 前增加 12 秒等待，保留旧探针固定 8 秒等待，不用于后续版本。

### sheng 移植交接（2026-12-30）

目标是让平板实际进入 PABL-FB 菜单，验证显示、按键、USB Fastboot 和供电，再评估常驻安装、Android 启动与恢复。设备档案、Kailua 覆盖层、原厂提取及静态校验已完成。v10 源码为 `d22712d`，普通版和探针版 Actions 均通过（52786538426、52786594642）。这不等于实机启动成功。仍保持 `extraction_only=true`、`supports_no_avb=false`，没有对原厂 DXE 打二进制补丁。

实测为用户执行 fastboot boot 后从回车到首次小米 Logo 的估计时间，不是单个驱动的运行时间。v6 首测后覆盖同版本完整包 `OS4.0.4.0.XNXCNXM`，从 B 槽变为 A 槽。v6 两槽计时一致，未验证各分区逐字节一致。

| 测试 | 约耗时 | 观察 |
|---|---:|---|
| 首测 / 入口额外等待 12 秒 | 数秒 / 20 秒多 | 黑屏后进入 Android，无可辨认色带 |
| v2 / v3 | 各 11 秒 | 白闪，无可辨认色带；不能按 GOP 等待档位推断绘制结果 |
| v4 / v5 | 17 / 11 秒 | PrePi 解压后延迟可见，SimpleFb 入口延迟未体现 |
| v6 | B、A 均 15 秒 | 与 RAM 入口延迟相符 |
| v7 / v8 | 各 21 秒 | 与 RAM 末尾及 ClockDxe 前后检查点执行相符 |
| v9 / v10 | 11 / 17–18 秒 | 未观察到 v9 首个 SPMI 后延迟；v10 更接近两个检查点 |

当前优先排查从 ClockDxe 后到 SPMIDxe 返回之间的启动路径，尤其是 SPMI 前后。手工计时不能排除跳过驱动、计时源变化或固定复位；PMIC 历史记录中的 PS_HOLD / HARD_RESET 也不能单独证明看门狗触发。尚未确认 LinuxLoader 入口或 GOP 绘制成功。

下次先核对 sheng 原厂 SPMI 初始化依赖和错误返回路径，结合原厂 ABL 对临时启动和分区启动的处理差异，决定下一项可区分原因的验证。不要继续单靠增加等待时间定位，也不要照搬其他机型的偏移。用户同意评估备用 B 槽对照方案，尚未制作或刷入。先核对槽状态、匹配备份和可用恢复路径，保留 A 槽；现有探针会主动重启，不能用于常驻安装。本轮未写入探针分区，未修改 GPT、ABL 或 UEFI。

### sheng v11：SPMI 协议观测（2026-12-31）

本地原厂 ABL 样本中，临时启动与普通启动均有调用同一 BootLinux 入口的路径。镜像来源及调用前处理不同，不能假设交接时外设状态完全一致，也没有证据表明必须改用分区启动。继续保留 A 槽，不做 B 槽写入。

原厂 SPMIDxe 的 DEPEX 为 TRUE。首次初始化遍历两组控制器配置，包含条件性寄存器写入；初始化例程返回非零时入口返回 EFI_DEVICE_ERROR，成功才尝试安装协议 `fa5f306b-f47d-4ac4-a47d-882f8204ec30`。不能由此认定真机一定执行了写操作或因此重启。

仅探针版改变：PostScmProbe 只记录阶段，PreSpmiProbe 和 PostSpmiProbe 分别在 SPMIDxe 两侧用 LocateProtocol 查询协议并输出独立的 `SHENG_V11_` 日志，不调用返回的接口。前者固定等待 4 秒，后者按查询结果等待。若前后分别为 NOT_FOUND、SUCCESS，支持期间发生了协议发布；若此前就已存在，后置成功不能归因于本次初始化。查询状态不是驱动入口返回值。

| 假设检查点顺序完整、计时源稳定 | 累计额外等待 | 以旧基线 11 秒估计到首次 Logo |
| --- | ---: | ---: |
| 仅完成前置等待 | 4 秒 | 15 秒 |
| 后置 EFI_NOT_FOUND | 8 秒 | 19 秒 |
| 后置 EFI_SUCCESS | 12 秒 | 23 秒 |
| 后置其他状态 | 16 秒 | 27 秒 |

屏幕串口输出未必可见，未开启 UART、内存串口或分区日志。若只能计时，录像记录回车至首次 Logo，并记录屏幕文字、白闪及 USB 变化。检查点跳过、固定复位、后续 LinuxLoader 自带等待等都会破坏上表假设；单次计时不能判定协议状态。探针不修改原厂 DXE，不保证原厂驱动只读，禁止刷入分区。

v11（`0bd2bf9`）完整校验与附件构建通过。实测从回车到 LCD 背光关闭约 11 秒，到首次小米 Logo 约 14 秒，前 11 秒为有背光的黑画面，随后约 3 秒背光熄灭，未明显观察到白闪，随后正常进入 Android。相比 v10 少约 3～4 秒，与移除 SCM 后等待相符；未读到协议状态，不能断定 SPMIDxe 已进入或复位原因。以后分别记录背光关闭与 Logo，不能把背光关闭视作已证实的复位时刻。

### sheng v12：观察固件卷镜像加载

仅探针版在 SCM 后注册 LoadedImage 通知。按 FV 文件 GUID 识别 PreSpmiProbe 的加载作为正对照，将 v11 前置入口的 4 秒等待移到该通知，仅计一次。观察到正对照后，若再收到 SPMIDxe 的加载通知，则额外等待 6 秒。见到 SPMIDxe 或后置探针文件即关闭监听。保留 v11 前后协议查询及后置等待；不替换 SPMIDxe，不更改调度顺序，不修改电源寄存器配置。

若沿用 v11 基线，且没有后置等待和其他超时，回车至背光熄灭 / 首次 Logo 的粗略参考为：

| 秒 | 解释 |
| --- | --- |
| 7 / 10 | 没有观测到正对照，通知机制或文件路径可能不适用，不能据此推断 SPMI 未加载 |
| 11 / 14 | 与仅正对照相符，不能排除加载前复位或通知未匹配 |
| 17 / 20 | 与两次通知均执行相符；支持到达镜像加载阶段，不证明驱动入口已执行或返回 |

若后置探针也运行，仍可能追加 4、8 或 12 秒。通知在 TPL_CALLBACK 运行，延迟会改变事件时序；预加载、通知推迟、跳过检查点或看门狗都可能让计时失真。优先保留录像及可见日志，不把单次时间当作结论。仅临时启动，不要写入分区。

v12 实测为 17 / 21 秒，无白闪、彩条或文字，正常进入 Android。与 SPMIDxe 加载通知的额外 6 秒相符，仍未观测到后置阶段；不证明入口执行或复位原因。

### sheng v13：在 DXE Core 直接观察入口调用

探针构建临时使用基于锁定 BaseCore 源文件生成的 Image.c。按固件卷文件 GUID 区分前置探针和 SPMIDxe。前置探针调用前等待 4 秒作为正对照；SPMIDxe 入口调用前等待 6 秒，入口正常返回后立即记录 EFI_STATUS 并等待 8 秒，然后才进入原有的 CoreExit 路径。若驱动主动调用 Exit() 或复位，不会执行该返回标记。原厂驱动、调度顺序和普通镜像未加入这段诊断。构建结束后恢复工作区的锁定源文件。

沿用 v11 的背光熄灭 / 首次 Logo 计时基线，若计时源可用且没有其它等待，约 11 / 14 秒对应仅正对照，约 17 / 20 秒对应已到入口调用前，约 25 / 28 秒起才支持入口正常返回；若后置探针也运行，可能再加 4、8 或 12 秒。调用前标记不证明入口实际执行，没有返回标记也不能区分主动 Exit、复位或卡住。只作临时启动，不写分区。

v13 实测为 17 / 20 秒，无白闪、彩条或文字，正常进入 Android。与到达直接调用前的检查点相符，没有观测到入口正常返回后的 8 秒等待。

### sheng v14：区分入口正常返回与有效主动退出

保留 v13 的 4 秒正对照、调用前 6 秒和正常返回后 8 秒。若 SPMIDxe 未经过正常返回、却进入 CoreExit 并通过已启动镜像、当前镜像和 ExitData 检查，则在恢复调用方 TPL 后、LongJump 前另记状态并等待 12 秒。普通返回的 CoreExit 不重复等待。SPMI 后置协议查询仍保留，但取消其状态分档延时，避免和退出标记混算。原厂 SPMIDxe 不修改。

以 v13 的 17 / 20 秒为参考，约 25 / 28 秒与正常返回相符，约 29 / 32 秒与有效主动 Exit() 相符；仍在 17 / 20 秒附近，表示未观测到两种退出等待。计时不能排除无效 Exit()、进入驱动前异常、驱动卡住或固定复位；结果变化也可能来自后续驱动。优先保留录像和可见日志，仅临时启动。

v14 实测仍为 17 / 20 秒，未观测到正常返回或有效主动 Exit 的额外等待。随后对当前 sheng（OS4.0.4.0.XNXCNXM，A 槽）做 Android 侧只读排查：`ro.boot.bootreason`、`sys.boot.reason`、`sys.boot.reason.last` 均为 `bootloader`；使用设备现有 su 读取时，pstore 为空，内核 PMIC PON 历史的末尾有多组 `Reset Trigger: PS_HOLD` / `Reset Type: HARD_RESET`。未找到能与本次探针一一对应的记录或 watchdog bark/bite 触发证据。`wdog bark_time 20000` 只是本次 Android 内核初始化时打印的配置值，不能解释探针约 20 秒出现 Logo。未重启设备或写入分区。

### sheng v15：检查是否经过默认异常处理器

保持 v14 的 DXE Core、SPMIDxe 和调度顺序，唯一诊断变量是通过 `PcdShengDisplayProbe` 取消默认异常处理器在完成转储后、调用已有复位逻辑前的 5 秒等待。递归异常和无上下文的提前复位分支不变；普通版保留原来的等待。成品校验要求 DxeCore 和 ArmCpuDxe 中均只出现对应构建模式的标记。

若 v14 确实通过这条完整异常转储路径复位，v15 预期由 17 / 20 秒提前至约 12 / 15 秒。若近似不变，只表示没有观测到这段等待，不能排除递归异常、转储过程中再次故障、其它异常处理器或硬件复位。即使提前也不能仅凭计时确认异常 PC 或指认具体驱动。仅临时启动，不写分区。

v15 实测只观测到首次 Logo 约 15 秒，未观测背光熄灭时刻。比 v14 的 Logo 提前约 5 秒，支持走过默认异常处理器的完整转储和复位路径，不能据此定位具体异常地址。Android 侧 pstore 仍为空。

### sheng v16：同步异常镜像归属

复用 DXE Debug Image Info 表按半开镜像范围查找异常 ELR，即使没有 PDB，也可用命中镜像的固件卷文件 GUID 区分是否为原厂 SPMIDxe。异常中的路径读取仅限已映射的可缓存 RAM，最多检查 256 字节。探针仍输出实际 ELR、ESR；默认异常处理器的最后等待根据分类编码，普通版仍固定等待 5 秒：

| 相对 v15 的额外等待 | 以 v15 Logo 约 15 秒估计 | 分类 |
| ---: | ---: | --- |
| 0 秒 | 15 秒 | 异步异常或无法安全确定归属；也可能未执行分类等待 |
| 4 秒 | 19 秒 | ELR 落在 SPMIDxe，ESR.EC 表示 Data Abort |
| 8 秒 | 23 秒 | ELR 落在 SPMIDxe，其他同步异常 |
| 12 秒 | 27 秒 | 同步异常，ELR 落在另一个能识别固件文件 GUID 的镜像 |

以上是黑屏时的分类信号，不足以推断具体寄存器或访问原因。非 SPMIDxe 的 ELR 也可能在其调用的其它镜像中。原厂 SPMIDxe、v14 入口标记和复位流程不变；只作临时启动，不写分区。

v16 实测约 16 秒背光熄灭、19 秒首次 Logo，执行临时启动后不久，屏幕偏上方短暂闪过条纹。Logo 时间与 SPMIDxe 内 Data Abort 的 4 秒档吻合；条纹不作为异常时刻或 GOP 已工作的证据。

### sheng v17：细分 SPMIDxe Data Abort

仍须同时满足同步异常、命中 SPMIDxe 的 ELR 和 Data Abort EC，才根据 ESR 的 DFSC 编码等待。保留原始 ELR、ESR、FAR 输出，并在确认匹配时输出 `SPMIDxe RVA`（ELR 减当时镜像加载基址）；不把 FAR 当作可读指针，也不默认它有效。其它镜像或异常类型不再编码等待。

| 相对 v15 的额外等待 | 背光熄灭 / 首次 Logo（粗略） | DFSC 类别 |
| ---: | ---: | --- |
| 0 秒 | 12 / 15 秒 | 未归类或未观察到有效等待 |
| 4 秒 | 16 / 19 秒 | Translation fault：0x04–0x07 或 0x2C |
| 8 秒 | 20 / 23 秒 | Access flag / Permission fault：0x08–0x0F |
| 12 秒 | 24 / 27 秒 | Synchronous external abort：0x10 或 0x14–0x17（含页表遍历） |

计时无法给出指令偏移或确定故障地址。原厂控制器基址落在现有 AOSS 静态映射内，但这既不覆盖任意实际访问地址，也不证明运行时权限或总线状态可用。暂不改动内存映射、显示、原厂 SPMIDxe 或电源配置；仅作临时启动。

v17 实测约 24 秒背光熄灭、27 秒首次 Logo，上方有横条闪过。结果与同步外部异常档相符，但没有读到原始 ESR、故障地址或指令偏移。

### sheng v18：区分同步外部异常的访问类型

沿用 v17 的镜像归属和 Data Abort 检查，仅细分其同步外部异常档。DFSC 为 0x14–0x17，或 0x10 且 S1PTW 置位时，归入页表遍历，不按 WnR 推断页表访问方向。0x10 且非页表遍历时，排除 CM 置位的维护操作，再按 WnR 分类。日志保留 RVA、原始 ESR、FAR 和相关位；FnV 置位时不把 FAR 解释为有效故障地址。

| 背光熄灭 / 首次 Logo（粗略） | 相对 v15 等待 | 与之相符的情况 |
| --- | ---: | --- |
| 12 / 15 秒 | 0 秒 | 未归类、维护操作或未观察到等待 |
| 16 / 19 秒 | 4 秒 | 非页表遍历，WnR=0（读方向） |
| 20 / 23 秒 | 8 秒 | 非页表遍历，WnR=1（写方向） |
| 24 / 27 秒 | 12 秒 | 页表遍历相关 |

计时不能确认具体指令、目标地址或外设。未改变原厂驱动、内存映射和显示配置；仅临时启动，不刷入分区。

## 硬件与固件基线对比

| 项目 | Xiaomi 15 Pro（`haotian` / `O2`） | Xiaomi 15（`dada` / `O3`） |
| --- | --- | --- |
| 机型 / 代号 / 型号 | `haotian` / `24101PNB7C` / `2410DPN6CC` | `dada` / `24129PN74C` / `24129PN74G` / `24129PN74I` |
| SoC / 平台 | Qualcomm SM8750（`Pakala`） | Qualcomm SM8750（`Pakala`） |
| 显示面板 | `1440x3200` LTPO Single-DSI CMD OLED（`Panel_O2_42_02_0a_ltpo_dsc_cmd.xml`、`sprconfig_o2_42_02_0a_dsc_cmd.xml`，已启用 `PcdPablTopSafeAreaPx = 120` 顶部安全区规避居中挖孔） | `1200x2670` LTPO Single-DSI CMD OLED（`Panel_O3_36_02_0b_ltpo_dsc_cmd.xml`、`Panel_O3_42_0d_0a_ltpo_dsc_cmd.xml`、`sprconfig_o3_*`，已启用 `PcdPablTopSafeAreaPx = 120` 顶部安全区规避居中挖孔） |
| 控制台列 / 行 | `180` 列 x `168` 行 | `150` 列 x `140` 行 |
| 引导与系统分区 | LUN4 `boot_a/b`（96 MiB）、`init_boot_a/b`（8 MiB）、`vendor_boot_a/b`（96 MiB）、`dtbo_a/b`（24 MiB）；LUN0 `logfs`（8 MiB）、`misc`（4 MiB） | 同左（LUN4 `boot_a/b` 96 MiB、`init_boot_a/b` 8 MiB、`vendor_boot_a/b` 96 MiB、`dtbo_a/b` 24 MiB、`recovery_a/b` 100 MiB；LUN0 `logfs` 8 MiB、`misc` 4 MiB） |
| BootImg 与厂商库 | BootImg v4（`pagesize=4096`，`uefi_haotian_nosb_v4.img`），绑定 `OemPlatformLibXiaomi.inf` | BootImg v4（`pagesize=4096`，`uefi_dada_nosb_v4.img`），绑定 `OemPlatformLibXiaomi.inf` |
| 字体驱动回退 | 原厂 `uefi.elf` 无 `FontDxe`，使用开源 `AndromedaPkg/Driver/FontDxe/FontDxe.inf`（ACPI 使用 36 字节开源 `DSDT.aml` 桩） | 原厂 `uefi.elf` 无 `FontDxe`，使用开源 `AndromedaPkg/Driver/FontDxe/FontDxe.inf`（ACPI 使用 36 字节开源 `DSDT.aml` 桩） |

## 内存映射与 `HWFence Shmem` 隔离（`haotian` / `dada` 通用）

`haotian` 与 `dada` 的原厂 `xbl_config.elf` 设备树布局及 `vendor_boot.img` 内核 DTB `/reserved-memory` 完全一致，`PlatformMemoryMapLib` 对两者采用同一保护性调整：

| 区域名称 | 起始地址 / 大小 | 说明 |
| --- | --- | --- |
| `Global SYNC` | `0x82600000`（`0x00100000`） | 全局同步保留区 |
| `Display Demura` | `0xA3500000`（`0x02C80000`） | 显示 Demura 保留区（同时覆盖原厂 DTB `ramoops-region` `0xA3500000..0xA3900000`） |
| `FD Reserved I` | `0xA7000000`（`0x00400000`） | 原厂 UEFI 固件描述符加载区（XBLCore TE 位于 `0xA7001F38`，`SecProtocolFinderLib` 解析 `SchedIntf`=`0xA703CE48`、`SecDtb`=`0xA703C0E8`） |
| `DBI Dump` | `0xB81C0000`（`0x05770000`） | DBI 异常转储保留区 |
| `DXE Heap` | `0xBD930000`（`0x174D0000`） | 截断在 `0xD4E00000` 之前，避开原厂 DTB `hwfence-shmem` 保留窗口 |
| `HWFence Shmem` | `0xD4E00000`（`0x00300000`） | 保护原厂 DTB `/reserved-memory/hwfence-shmem`（`0xD4E23000..0xD5100000`）免受 DXE 堆写入 |
| `Kernel Log` | `0xF3000000`（`0x00200000`） | 热重启 UEFI 环形日志与按需 Linux `ramoops` 窗口（位于原厂 `trust_ui_vm_region@f3800000` 下方空闲区间） |
| `Display Reserved` | `0xFC800000`（`0x02B00000`） | 显示帧缓冲保留区 |
| `UEFI FD` | `0xFF300000`（`0x00400000`） | PABL-FB UEFI 固件加载区 |

`PlatformConfigurationMapLib` 中的 `DloadCookieAddr`（`0x01FD9000`）与 `DRAM_CLK_PERIOD_ADDR`（`0x240BA050`）已分别与 `haotian` 及 `dada` 原厂 `xbl_config.elf` 核对一致，同时关闭了多线程 FV 解压与零售自动刷写 `logfs` 等 Post-ABL 不兼容开关。

## 小米厂商扩展（`OemPlatformLibXiaomi`）与 HyperOS 4 NO_AVB 适配

HyperOS 4（如 `haotian` `OS4.0.5.0.XOBCN` 与 `dada` `OS4.0.5.0.XOCCNXM`）一阶段 `/init`（或 KSU-LKM 下的 `/init.real`）在 `android::fs_mgr::ReadDefaultFstab()` 内联的 `InjectMiProductMountEntries` 中会对 `/mnt/vendor/mi_product` 动态注入 `ext4` 与 `erofs` 两个硬编码挂载项，并显式写入 `fs_mgr_flags |= 0x0004D401`（其中 bit 14 `0x4000` 为 `avb` 标志，且绑定 `vbmeta_partition = "vbmeta"`）。实测检查 `dada` `OS4.0.5.0.XOCCNXM` `init_boot.img` 的 `/init` ELF，`InjectMiProductMountEntries` 与 `0x0004D401` 装载指令对（`0x1530a8`，`w19`）均与 `OemPlatformLibXiaomi` 特征完全匹配。

`OemPlatformLibXiaomi` 在 `BootLinux` 触发 `ShouldStripFirstStageAvb()` 时，通过 `OemPlatformPatchFirstStageInit()` 对内存中的一阶段 `init` / `init.real` ELF 执行按需特征扫描与热补丁：

- 仅当 ELF 中存在 `"InjectMiProductMountEntries"` 符号特征串时才启用扫描（HyperOS 3 不触发，安全跳过）。
- 匹配装载 `0x0004D401` 的 AArch64 指令对（`MOVZ Wd, #0xD401` + `MOVK Wd, #0x4, LSL #16` 及其反序形式），将低 16 位立即数改写为 `0x9401`（即 `0x0004D401 -> 0x00049401`），精准清除 bit 14 `avb` 标志位并保留其余标志（`wait`、`first_stage_mount`、`slotselect`、`logical`、`nofail`）。

### PABL-FB 专用快捷键覆写（`Vol Up + Vol Down`）

小米设备原厂 ABL 将单按 `Vol Down` 固定分配给原厂 Fastboot、单按 `Vol Up` 分配给原厂 Recovery，若沿用通用 `SCAN_DOWN` 快捷键会在按键阶段直接与原厂 ABL 快捷键冲突。`OemPlatformLibXiaomi` 通过 `OemPlatformGetFastbootHotkey()` 将 `LinuxLoader` 判定进入 PABL-FB 菜单的快捷键覆写为 `SCAN_ESC`（`0x17`）：

- 依据原厂 `ButtonsDxe.efi` 键码映射（`haotian` 与 `dada` 二进制完全一致），同时按住音量上与音量下（`VOL+` + `VOL-`）时驱动输出 `ScanCode = 0x17`（`SCAN_ESC`）。
- 正常开机或重启过程中，在原厂 ABL 移交至 Post-ABL UEFI 后同时按住 `Vol Up + Vol Down`，即可拦截并进入 PABL-FB Fastboot 菜单（包括从 Recovery 接力或默认目标为 Android / UEFI ESP 时）。
- `MenuKeysDetection` 对 `SCAN_ESC` 不执行任何菜单移动或确认动作，同时 `GetKeyPress()` 在读取后立即重置按键缓冲，不会导致进入菜单后误触发操作。

## Post-ABL DXE 二进制兼容性补丁（共 8 个驱动）

各机型均对各自原厂 `uefi.elf` 提取的以下 8 个驱动实施了 Post-ABL 兼容性补丁（均不加载 `GlinkDxe` 与 `QRKSDxe`）。其中 Xiaomi 15 Ultra 的 `OS4.0.5.0.XOACNXM` 固件中 `ClockDxe`、`SPMIDxe`、`QcomWDogDxe`、`UsbConfigDxe`、`EXFG` 与 `haotian` 原厂未打补丁字节完全一致，而 `UFSDxe`、`PmicDxe`、`QcomChargerDxeLA` 属于较新构建批次，内部偏移已重新逆向验证（且已核实 `PmicDxe` 补丁区间无 `.reloc` 重定位项）：

### Xiaomi 15 Pro（`haotian`）补丁偏移

- `ClockDxe.efi`（`@0x040E4 -> 13000014`）：跳过 `Clock_DriverInit` 末尾的 SM8750 CESTA 重初始化循环，保留原厂 ABL 建立的显示时钟与 DSI Auto-Refresh 状态。
- `SPMIDxe.efi`（`@0x0157C -> 00008052c0035fd6`、`@0x02DC0 -> 00008052c0035fd6`）：拦截 SPMI 写路径并跳过 Post-ABL 二次初始化。
- `QcomWDogDxe.efi`（`@0x02450 -> 00008052c0035fd6`）：跳过二次看门狗初始化。
- `UFSDxe.efi`（`@0x0AFA8 -> 210080d2fe050094`、`@0x1201C -> e00313aa0100805254fcff9703000014`、`@0x1BC94 -> 00008052c0035fd6`）：保留原厂 ABL 初始化好的 UFS 控制器状态并跳过二次 IOMMU 配置。
- `UsbConfigDxe.efi`（`@0x03FE4 -> 6e000014`、`@0x04BF8 -> 09000014`）：跳过二次 USB IOMMU 绑定并在 `ExitBootServices` 时保留 USB0 控制器状态。
- `EXFG.efi`（`@0x01828 -> 0b000014`）：在 `ExFg_Init` 中强制跳过 `cp_i2c_init` 电荷泵 I2C 写初始化序列，使小米外置电量计驱动仅执行只读 I2C 遥测查询（加载于 `APRIORI.inc` 中 `I2CDxe` 之后、`SPMIDxe` 之前）。
- `PmicDxe.efi`（`@0x15DAC -> 00008052c0035fd6`、`@0x1F894 -> 00008052c0035fd6`、`@0x17350` 176 字节 AArch64 跳板）：跳过 `pm_post_pmic_initialization` 并对 SPMI 长写包装函数实施写保护；同时将 `pm_chg_get_vbatt` 重定向为通过 `gBS->LocateProtocol` 获取只读 `EXFG` 协议（`0a6063f5-8fea-4c48-9143-911c2a8e7eb6`）并调用 `EFI_GetOneVbat` 读取真实电池电压。
- `QcomChargerDxeLA.efi`（`@0x0DDB8 -> e0031faa`、`@0x0DDC0 -> 22038052`）：跳过依赖 SPMI 写的 `BATT_THERM` ADC 温度查询并固定返回 `25` °C，使 `ChargerExDxe` 在只读 PMIC 环境下为 Fastboot UI 与低电量刷机阈值保护提供实时电池电压查询。

### Xiaomi 15（`dada` / `OS4.0.5.0.XOCCNXM`）补丁偏移

- `ClockDxe.efi`（`@0x040E4 -> 13000014`）：同 `haotian`。
- `SPMIDxe.efi`（`@0x0157C -> 00008052c0035fd6`、`@0x02DC0 -> 00008052c0035fd6`）：同 `haotian`。
- `QcomWDogDxe.efi`（`@0x02450 -> 00008052c0035fd6`）：同 `haotian`。
- `UsbConfigDxe.efi`（`@0x03FE4 -> 6e000014`、`@0x04BF8 -> 09000014`）：同 `haotian`。
- `EXFG.efi`（`@0x01828 -> 0b000014`）：同 `haotian`。
- `UFSDxe.efi`（`@0x0AFA8 -> 210080d2fe050094`、`@0x12050 -> e00313aa0100805254fcff9703000014`、`@0x1BCCC -> 00008052c0035fd6`）：适配 `OS4.0.5.0.XOCCNXM` 偏移（`bl` 相对目标 `0x111a8` 保持一致）。
- `PmicDxe.efi`（`@0x15DC8 -> 00008052c0035fd6`、`@0x1F9B4 -> 00008052c0035fd6`、`@0x1736C` 176 字节 AArch64 跳板）：适配 `OS4.0.5.0.XOCCNXM` 偏移，跳板绑定当前版本 `gBS`（`0x3CC18`）、`gEfiExFgProtocolGuid`（`0x35268`）与 `.data` 未引用缓存槽位（`0x3FE50`）。
- `QcomChargerDxeLA.efi`（`@0x0DDF8 -> e0031faa`、`@0x0DE00 -> 22038052`）：跳过 `BATT_THERM` ADC 查询并固定返回 `25` °C。

### Xiaomi 15 Ultra（`xuanyuan` / `OS4.0.5.0.XOACNXM`）补丁偏移

- `ClockDxe.efi`（`@0x040E4 -> 13000014`）：同 `haotian`。
- `SPMIDxe.efi`（`@0x0157C -> 00008052c0035fd6`、`@0x02DC0 -> 00008052c0035fd6`）：同 `haotian`。
- `QcomWDogDxe.efi`（`@0x02450 -> 00008052c0035fd6`）：同 `haotian`。
- `UFSDxe.efi`（`@0x0AFA8 -> 210080d2fe050094`、`@0x12050 -> e00313aa0100805254fcff9703000014`、`@0x1BCCC -> 00008052c0035fd6`）：适配 `OS4.0.5.0.XOACNXM` 偏移，保留 ABL 初始化的 UFS 控制器状态并跳过二次 IOMMU / UFS 初始化。
- `UsbConfigDxe.efi`（`@0x03FE4 -> 6e000014`、`@0x04BF8 -> 09000014`）：同 `haotian`。
- `EXFG.efi`（`@0x01828 -> 0b000014`）：同 `haotian`。
- `PmicDxe.efi`（`@0x15DB8 -> 00008052c0035fd6`、`@0x1F9A4 -> 00008052c0035fd6`、`@0x1735C` 176 字节 AArch64 跳板）：按 15U `OS4.0.5.0.XOACNXM` 原厂 `PmicDxe.efi` 独立定位与校验；跳板将 `pm_chg_get_vbatt` 重定向到只读 `EXFG` 协议的 `EFI_GetOneVbat`，并跳过二次 PMIC 初始化与 SPMI 长写。
- `QcomChargerDxeLA.efi`（`@0x0DDF8 -> e0031faa`、`@0x0DE00 -> 22038052`）：按 15U `OS4.0.5.0.XOACNXM` 原厂 `QcomChargerDxeLA.efi` 独立定位，跳过 `BATT_THERM` ADC 查询并固定返回 `25` °C。
- 全部 8 个驱动补丁区间已核实无 `.reloc` 重定位冲突；原厂内层 Freeform 清单包含 88 项 RawFiles（补齐 `Panel_P11_42_0d_0a_p10_dsc_cmd.xml` 与 `Panel_P12X_42_02_0a_dsc_cmd.xml`）。

### Redmi K90 Ultra（`warsaw` / `OS4.0.8.0.XHPCNXM`）补丁偏移

- `ClockDxe.efi`（`@0x040E4 -> 13000014`）：跳过 `Clock_DriverInit` 末尾的二次时钟重初始化循环。
- `SPMIDxe.efi`（`@0x0157C -> 00008052c0035fd6`、`@0x02DC0 -> 00008052c0035fd6`）：拦截 SPMI 写路径并跳过 Post-ABL 二次初始化。
- `QcomWDogDxe.efi`（`@0x02450 -> 00008052c0035fd6`）：跳过二次看门狗初始化。
- `UsbConfigDxe.efi`（`@0x03FE4 -> 6e000014`、`@0x04BF8 -> 09000014`）：跳过二次 USB IOMMU 绑定并在 `ExitBootServices` 时保留 USB0 控制器状态。
- `EXFG.efi`（`@0x01828 -> 0b000014`）：跳过电荷泵 I2C 写初始化，保留只读 I2C 遥测。
- `UFSDxe.efi`（`@0x0AFA8 -> 210080d2fe050094`、`@0x12050 -> e00313aa0100805254fcff9703000014`、`@0x1BCCC -> 00008052c0035fd6`）：保留 ABL 初始化的 UFS 控制器状态并跳过二次 IOMMU / UFS 初始化。
- `PmicDxe.efi`（`@0x15DB8 -> 00008052c0035fd6`、`@0x1F9A4 -> 00008052c0035fd6`、`@0x1735C` 176 字节 AArch64 跳板）：跳过二次 PMIC 初始化并对 SPMI 长写包装函数实施写保护；跳板将 `pm_chg_get_vbatt` 重定向到只读 `EXFG` 协议的 `EFI_GetOneVbat`，绑定 `gBS`（`0x3CCA8`）、`gEfiExFgProtocolGuid`（`0x35268`）与 `.data` 缓存槽位（`0x40FE8`）。
- `QcomChargerDxeLA.efi`（`@0x0E218 -> e0031faa`、`@0x0E220 -> 22038052`）：跳过 `BATT_THERM` ADC 查询并固定返回 `25` °C。

### Redmi K90（`annibale` / `OS4.0.7.0.XPKCNXM`）补丁偏移

- `ClockDxe.efi`（`@0x040E4 -> 13000014`）、`SPMIDxe.efi`（`@0x0157C`、`@0x02DC0 -> 00008052c0035fd6`）、`QcomWDogDxe.efi`（`@0x02450 -> 00008052c0035fd6`）、`UFSDxe.efi`（`@0x0AFA8`、`@0x12050`、`@0x1BCCC`）、`UsbConfigDxe.efi`（`@0x03FE4`、`@0x04BF8`）：与 `warsaw` 原厂未打补丁字节完全一致，偏移沿用。
- `EXFG.efi`（`@0x01828 -> 0b000014`）：二进制与 `warsaw` 不同，但经 `ExFg_Init` 中 `cp_i2c_init` 调用分支独立定位确认偏移相同，跳过电荷泵 I2C 写初始化，保留只读 I2C 遥测。
- `PmicDxe.efi`（`@0x15DB8 -> 00008052c0035fd6`、`@0x1F9A4 -> 00008052c0035fd6`、`@0x1735C` 176 字节 AArch64 跳板）：三点偏移与 `warsaw` 相同（`pm_post_pmic_initialization` 特征常量、SPMI 长写包装、`pm_chg_get_vbatt` 入口均独立验证）；跳板绑定当前版本 `gBS`（`0x3CC18`）、`gEfiExFgProtocolGuid`（`0x35268`）与 `.data` 缓存槽位（`0x40FE8`），与 `warsaw` 跳板仅差 1 字节。
- `QcomChargerDxeLA.efi`（`@0x0DE98 -> e0031faa`、`@0x0DEA0 -> 22038052`）：经 `BATT_THERM` 字符串唯一引用重新定位，相对 `warsaw`（`0x0E218`/`0x0E220`）前移 `0x380`；跳过 `BATT_THERM` ADC 查询并固定返回 `25` °C。
- 全部 8 个驱动补丁区间已核实无 `.reloc` 重定位冲突。

### Xiaomi Pad 8 Pro（`piano` / `OS4.0.5.0.XPYCNXM`）补丁偏移

- `ClockDxe.efi`（`@0x040E4 -> 13000014`）：跳过 `Clock_DriverInit` 末尾的 SM8750 CESTA 重初始化循环。
- `SPMIDxe.efi`（`@0x0157C -> 00008052c0035fd6`、`@0x02DC0 -> 00008052c0035fd6`）：拦截 SPMI 写路径并跳过 Post-ABL 二次初始化。
- `QcomWDogDxe.efi`（`@0x02450 -> 00008052c0035fd6`）：跳过二次看门狗初始化。
- `UFSDxe.efi`（`@0x0AFA8 -> 210080d2fe050094`、`@0x12050 -> e00313aa0100805254fcff9703000014`、`@0x1BCCC -> 00008052c0035fd6`）：与 `dada` `OS4.0.5.0.XOCCNXM` 一致，保留 ABL 初始化的 UFS 控制器状态并跳过二次 IOMMU / UFS 初始化。`QRKSDxe` 按仓库统一方案省略，不再需要早期适配在 `UFSDxe` `GPTListenerInit`（`0x13884`）上的临时补丁。
- `UsbConfigDxe.efi`（`@0x03FE4 -> 6e000014`、`@0x04BF8 -> 09000014`）：跳过二次 USB IOMMU 绑定并在 `ExitBootServices` 时保留 USB0 控制器状态。
- `EXFG.efi`（`@0x01830 -> 0b000014`）：相对 `dada` / `warsaw`（`0x01828`）后移 8 字节，按 piano 原厂驱动独立定位；跳过电荷泵 I2C 写初始化，保留只读 I2C 遥测。
- `PmicDxe.efi`（`@0x15DB8 -> 00008052c0035fd6`、`@0x1F9A4 -> 00008052c0035fd6`、`@0x1735C` 176 字节 AArch64 跳板）：按 piano 原厂版本重算跳板绑定地址，将 `pm_chg_get_vbatt` 重定向至只读 `EXFG` 协议的 `EFI_GetOneVbat`。
- `QcomChargerDxeLA.efi`（`@0x0DDF8 -> e0031faa`、`@0x0DE00 -> 22038052`）：跳过 `BATT_THERM` ADC 查询并固定返回 `25` °C。
- 全部 8 个驱动补丁区间已核实无 `.reloc` 重定位冲突。

### Redmi Turbo 4 Pro（`onyx` / `OS4.0.4.0.XOLCNXM`）补丁偏移

- `ClockDxe.efi`（`@0x04200 -> 13000014`）：跳过 `Clock_DriverInit` 末尾的二次时钟重初始化循环（`onyx` 的 `ClockDxe` 与 `dada` 为不同构建，偏移不沿用 `0x040E4`）。
- `SPMIDxe.efi`（`@0x0157C -> 00008052c0035fd6`、`@0x02DC0 -> 00008052c0035fd6`）：拦截 SPMI 写路径并跳过 Post-ABL 二次初始化。
- `QcomWDogDxe.efi`（`@0x02450 -> 00008052c0035fd6`）：跳过二次看门狗初始化。
- `UFSDxe.efi`（`@0x0AFA8 -> 210080d2fe050094`、`@0x12050 -> e00313aa0100805254fcff9703000014`、`@0x1BCCC -> 00008052c0035fd6`）：保留原厂 ABL 初始化好的 UFS 控制器状态并跳过二次 IOMMU / UFS 初始化。
- `UsbConfigDxe.efi`（`@0x03FE4 -> 6e000014`、`@0x04BF8 -> 09000014`）：跳过二次 USB IOMMU 绑定并在 `ExitBootServices` 时保留 USB0 控制器状态。
- `EXFG.efi`（`@0x01828 -> 0b000014`）：在 `ExFg_Init` 中跳过电荷泵 I2C 写初始化序列，只保留只读 I2C 遥测查询。
- `PmicDxe.efi`（`@0x16B34 -> 00008052c0035fd6`、`@0x207DC -> 00008052c0035fd6`、`@0x18110` 176 字节 AArch64 跳板）：跳过二次 PMIC 初始化并对 SPMI 长写包装函数实施写保护；跳板将 `pm_chg_get_vbatt` 重定向到只读 `EXFG` 协议的 `EFI_GetOneVbat`，绑定 `gBS`（`0x3C740`）、`gEfiExFgProtocolGuid`（`0x36268`）与 `.data` 缓存槽位（`0x40FF8`）。
- `QcomChargerDxeLA.efi`（`@0x0DD00 -> e0031faa`、`@0x0DD08 -> 22038052`）：跳过 `BATT_THERM` ADC 查询并固定返回 `25` °C。
- 全部 8 个驱动补丁区间已核实无 `.reloc` 重定位冲突。

`warsaw` 的原厂 `uefi.elf` 无 `FontDxe`，统一使用仓库内置开源实现 `AndromedaPkg/Driver/FontDxe/FontDxe.inf` 与 36 字节开源 `ACPI/DSDT.aml` 头部桩；原厂 `dtbo` 的 `qcom,dsi-default-panel` 指向通用 `nt37801_wqhd_plus_vid`，但 `xiaomi,panel-id='P12X B'`、原厂 `Panel_P12X_42_02_0a_dsc_cmd.xml` 与触摸坐标 `1280x2772` 均指向 P12X，当前按 P12X 适配；实机运行照片已确认该适配下菜单显示正常，`dtbo` 默认面板指针与最终点亮面板仍建议结合日志复核。

> [!CAUTION]
> **未经对目标版本原厂固件逆向验证前，严禁跨版本或跨机型直接套用 `SPMIDxe`、`PmicDxe`、`EXFG` 或 `QcomChargerDxeLA` 二进制补丁偏移；错误的 PMIC / SPMI 寄存器或 I2C 电荷泵写操作可能导致供电异常甚至永久损坏设备硬件。**
>
> 由于 `QcomChargerDxeLA.efi` 的 `BATT_THERM` 温度采样已被补丁替换为恒定返回 `25` °C，Post-ABL UEFI / Fastboot 运行期间软件层无法感知真实电池温度，UEFI 阶段的软件过温与低温充电保护处于失效状态。**严禁在高温、低温、散热不良或无人值守状态下长时间停留在 Post-ABL UEFI / Fastboot 界面连接电源或充电，否则可能因电池异常发热引发鼓包、热失控起火、永久损坏硬件甚至造成人身伤害事故**（引导进入操作系统内核或重启回原厂 ABL 后将恢复由各自驱动接管温控）。
>
> **在完成原厂完整分区备份、且确认已刷回目标系统版本对应的完整原厂签名镜像之前，严禁执行 Bootloader 回锁操作（如 `fastboot oem lock` / `flash_all_lock`），否则将导致不可逆的启动失败或设备变砖。**

## 试机验证与分区备份建议

1. 备份关键原厂分区：在任何刷写操作前，先通过 `adb`（root）或 9008 模式完整备份 `boot_a`/`boot_b`、`init_boot_a`/`init_boot_b`、`vendor_boot_a`/`vendor_boot_b`、`dtbo_a`/`dtbo_b`、`vbmeta_a`/`vbmeta_b`、`vbmeta_system_a`/`vbmeta_system_b`、`gpt_main4`、`persist`、`modemst1`、`modemst2`、`fsg`、`fsc` 与 `devinfo`。
2. 优先非破坏性内存引导：在已解锁 Bootloader 的设备上进入原厂 Fastboot 后，优先使用以下命令从内存试启动 PABL-FB（不改写物理 `boot` 分区）：

```powershell
# Xiaomi 15 Pro (haotian)
fastboot boot output/target/product/sm8750/xiaomi-haotian/nosb_debug/images/uefi_haotian_nosb_v4.img

# Xiaomi 15 (dada)
fastboot boot output/target/product/sm8750/xiaomi-dada/nosb_debug/images/uefi_dada_nosb_v4.img

# Redmi K90 Ultra (warsaw)
fastboot boot output/target/product/sm8750/xiaomi-warsaw/nosb_debug/images/uefi_warsaw_nosb_v4.img

# Xiaomi Pad 8 Pro (piano)
fastboot boot output/target/product/sm8750/xiaomi-piano/nosb_debug/images/uefi_piano_nosb_v4.img
```

1. Android OTA Bridge（`android_ota`）说明：使用 `scripts/gpt_tool.py`（`noavb-rename`）生成零空洞更名 LUN4 分区表（`xbmeta_a` / `qvmfw_a` / `qvmfw_b`）后，`pabld` 会零配置自动发现更名分区并在 `update_engine` 私有命名空间内动态符号链接为 `vbmeta_a`、`pvmfw_a`、`pvmfw_b`（动态解析 `/dev/block/bootdevice/by-name`；旧版打洞用户安装新版模块时自动备份并原地迁移）；同时针对 HyperOS 4 的 `update_engine_lazy` 懒加载服务架构与 KernelSU `ksu` 域权限，模块自动识别 `update_engine_lazy` / `update_engine_resident` 并通过 `LazyServiceRegistrar::forcePersist(true)` 保持私有命名空间钩子常驻，避免无客户端自动退出导致丢失映射。若无需钉住无校验 `abl`/`xbl`，建议将 `pinned_partitions` 设为 `none`，仅保留 `TrailingBoot`、`flash-pabl` 与 `init_boot` 自动修补。

## 实机验证与待测记录

已实机验证项目（Xiaomi 15 Pro / `haotian` / HyperOS `OS4.0.5.0.XOBCN`）：

- PABL-FB 菜单引导与画面输出：`Panel_O2_42_02_0a_ltpo_dsc_cmd.xml` Command-Mode Auto-Refresh、`SimpleFbDxe` 显示刷新、`logfs` 日志留存与 `KeyMint` NO_AVB 4 步状态注入（`Color=0, Unlocked=0, PkSrc=vbmeta_system_a`）均正常工作。
- NO_AVB 内核引导通过：通过 `OemPlatformLibXiaomi` 清除 `InjectMiProductMountEntries` 的硬编码 `avb` 位（`0x0004D401 -> 0x00049401`），Android 一阶段与二阶段成功挂载并启动进入系统。
- FBE 用户数据解密通过：`NoAVB KeyMint` 与原厂 KeyMint 上下文对齐，用户空间 `/data` 解密正常。
- 有/无 PABL 无损自由切换：实机验证在刷入 PABL-FB（NO_AVB / TrailingBoot）与恢复原厂无 PABL 引导之间可自由往返切换，全程不丢失用户数据（操作前仍建议自行备份个人重要数据）。

已实机验证项目（Xiaomi 15 / `dada` / HyperOS `OS4.0.5.0.XOCCNXM`）：

- `abl` / `xbl` 基线核对与更换：`OS4.0.5.0.XOCCNXM` 自带 `abl_a`（`2026-11-01` 安全补丁）已移除 `NoAVBLoadReqImage` / `LoadImageAndAuthVB1` 并将 `GetAVBVersion()` 硬编码返回 `2`；换用官方签名 `2026-01-30` 版 `abl.img`（`2026-01-01` 补丁，`ECDSA-P384` 证书链一致，MBN v7 `ARB=0`）后恢复 `NO_AVB` 并跳过 `Sending Milestone Call`。当前 `xbl_a`（`BOOT.MXF.2.5.1-00265-PAKALA-1.104421.2`）与 `2026-01-30` 版非签名区 0 差异，无需刷写 `xbl`。
- PABL-FB 启动与交互：移除 `QRKSDxe`（避免触发 TZ `GPTListener` 回调访问原厂 XBL 阶段残留句柄 `0xD701D0B0`）后，`fastboot boot` 内存引导与冷启动均一次点亮进入 PABL-FB 菜单（面板 `qcom,mdss_dsi_o3_42_0d_0a_dsc_cmd` / `Panel_O3_42_0d_0a_ltpo_dsc_cmd.xml`），菜单显示、USB Fastboot 与 `EXFG` 电量读取均正常。
- `noavb-orange` 与回锁 `noavb-green` 整链对齐：`noavb-orange` 保数据切换正常启动（KeyMint / SPU / FRS / `VBSendMilestone` 全部 `Success`）；PABL-FB 回锁（`RPMB locked` + `noavb-green`）清数据后冷启动正常，`fastboot oem verify-oem-rot` 返回 `PASS (OEM RoT active)`，系统内 `/proc/bootconfig` 对齐 `verifiedbootstate="green"`、`vbmeta.device_state="locked"`、`dp="0x0"`、`vbmeta.size="18496"`，整链 VBH 与原厂完全一致（`9f19a3374426126239c565ceccf1bd496bb572832c4c5bc187f4860f68930ad4`）。
- Android OTA Bridge 部署：`pabl_ota_bridge` 在 KernelSU 环境下安装正常，自动识别零空洞更名布局（`xbmeta_a` / `qvmfw_a` / `qvmfw_b`）并成功导入原厂基线（`xbl_a` 使用 `--stock-is-native-noavb`）。

Xiaomi Pad 8 Pro（`piano` / `OS4.0.5.0.XPYCNXM`）实机记录：

- 设备所有者已在早期 v2.x 构建上实机验证：配合 NO_AVB 分区表、尾随内核与修补版 `init_boot` 成功引导 Android 并取得 KernelSU root，PABL-FB 下 USB Fastboot 正常枚举、`battery-voltage` 可读。当时仍加载 `QRKSDxe`，启动期 TZ `GPTListener` 回调（命令 `0x402`）解引用原厂 XBL 阶段残留句柄导致缺页异常，曾以 `UFSDxe` `GPTListenerInit`（`0x13884`）直接返回 `EFI_UNSUPPORTED` 规避；v3 起随仓库统一方案省略 `QRKSDxe`，该补丁不再需要。
- 本基线的编译与 `verify_rebuilt_images.py` 静态校验已通过，最终镜像待实机复核。

Redmi K90 Ultra（`warsaw` / `OS4.0.8.0.XHPCNXM`）实机运行记录：

> 运行环境要求：必须使用 3.0.302.0 版本的 ABL 和 XBL。

设备所有者提供的实机照片显示 PABL-FB 菜单与 Android OTA Bridge 均能正常运行。照片中的构建为 `v2.1.0 (#9, a52fab2, 2026-12-25)`，OTA 模块为 `v2.1.0 (#4)`；本 PR 的源码已完成本地复核构建，版本信息由合入主干后统一刷新，最终镜像仍建议在实机上复测一次。照片中的设备序列号已遮挡。

![warsaw PABL-FB 实机运行](../assets/xiaomi-warsaw-pabl-fb.jpg)

![warsaw Android OTA Bridge 实机界面](../assets/xiaomi-warsaw-ota-bridge.jpg)

待实机细测项目（`warsaw` 与通用细测项）：

- Redmi K90 Ultra（`warsaw` / `OS4.0.8.0.XHPCNXM`）在上述实机运行基础上继续细测 NO_AVB 零空洞更名分区表的 OTA 迁移与 `HWFence Shmem`；另需结合日志确认 `dtbo` 默认面板指针仍指向 `nt37801` 时系统实际点亮的面板。
- Xiaomi 15（`dada`）与同平台机型在零空洞更名布局下跨版本增量/全量系统 OTA 在线迁移的长期稳定性。
- `EXFG` 只读 `EFI_GetOneVbat` 经 `PmicDxe` 跳板在 Fastboot 菜单中上报的实时电池电压精度及 `UFS` / `USB` 在 Post-ABL 下的热插拔与高速传输稳定性。
- 按键驱动（`ButtonsDxe` 音量上下键与电源键）响应、`Vol Up + Vol Down`（`SCAN_ESC`）冷启动/重启进入 PABL-FB 快捷键实机触发时机，及 `PM_PON_SOFT_SPARE(0x7148)` 定向重启标志兼容性细节。

## 构建与校验命令

构建 `xiaomi-haotian`（锁定基线 `OS3.0.3.0.WOBCNXM`）、`xiaomi-dada`（锁定基线 `OS4.0.5.0.XOCCNXM`）、`xiaomi-warsaw`（锁定基线 `OS4.0.8.0.XHPCNXM`）与 `xiaomi-mayfly`（锁定基线 `FACTORY-MAYFLY-22.06.22_12.0`）前，需使用统一提取脚本 `scripts/extract_dxe.py` 从对应版本的本地原厂 `.tgz` 压缩线刷包、已解压目录或最小种子包严格按配置文件固定偏移提取并修补所需 DXE、`RawFiles` 及 Android 设备树产物（36 字节开源 `ACPI/DSDT.aml` 桩与 72 字节空 Linux FDT 桩已在 `src_overlay/` 中直接提供）。脚本会自动通过 `tar` 流式提前截断读取 `uefi.elf` 与 `vendor_boot.img`（无需解压 10+ GiB 的 `super.img` 与整包文件夹），并将产物保留在本地未追踪的 `extracted/<soc>/<device>/` 目录作为加速编译中间件（传入非基线版本固件包会立即因输入/补丁后 SHA-256 不匹配报错退出）：

```powershell
# 直接传入未解压的原厂 .tgz 线刷包（也兼容传入已解压目录、最小种子包或 --firmware-dir）
python scripts\extract_dxe.py --device sm8750/xiaomi-haotian --firmware <path_to_haotian_images_OS3.0.3.0.WOBCNXM.tgz> --skip-if-cached
python scripts\extract_dxe.py --device sm8750/xiaomi-dada --firmware <path_to_dada_images_OS4.0.5.0.XOCCNXM.tgz> --skip-if-cached
python scripts\extract_dxe.py --device sm8750/xiaomi-warsaw --firmware <path_to_warsaw_images_OS4.0.8.0.XHPCNXM.tgz> --skip-if-cached
python scripts\extract_dxe.py --device sm8475/xiaomi-mayfly --firmware <path_to_FACTORY-MAYFLY-22.06.22_12.0> --skip-if-cached

# 或使用通用归档提取工具单独从 .tgz 中秒级提取所需原始镜像（--print-cmd 可打印原生 tar -xzf 命令）
python scripts\firmware_archive.py --archive <path_to_xiaomi_fastboot_rom.tgz> --out-dir extracted_rom_min --preset dxe

# 若高速下载通道受限，可直接从远程小米全量卡刷包（ota_full-*.zip）流式提取最小种子输入或一键生成确定性种子包（仅拉取约 4~5 MiB，无需下载 8+ GiB 整包）
python scripts\payload_extract.py --source https://cdnorg.d.miui.com/<ver>/<ota_full>.zip --list
python scripts\payload_extract.py --source https://cdnorg.d.miui.com/<ver>/<ota_full>.zip --out-dir extracted_seed_in --preset seed
python scripts\extract_dxe.py --device sm8750/xiaomi-dada --firmware https://cdnorg.d.miui.com/<ver>/<dada_ota_full>.zip --export-seed seeds/sm8750-xiaomi-dada.tar.xz
```

```bash
# Xiaomi 15 Pro (haotian)
bash scripts/build.sh --target sm8750/xiaomi-haotian

# Xiaomi 15 (dada)
bash scripts/build.sh --target sm8750/xiaomi-dada

# Redmi K90 Ultra (warsaw)
bash scripts/build.sh --target sm8750/xiaomi-warsaw

# Xiaomi 12S (mayfly)
bash scripts/build.sh --target sm8475/xiaomi-mayfly
```

```powershell
python scripts\verify_rebuilt_images.py --device-spec sm8750/xiaomi-haotian
python scripts\verify_rebuilt_images.py --device-spec sm8750/xiaomi-dada
python scripts\verify_rebuilt_images.py --device-spec sm8750/xiaomi-warsaw
python scripts\verify_rebuilt_images.py --device-spec sm8475/xiaomi-mayfly
```

## Redmi Turbo 4 Pro（`sm8735/xiaomi-onyx`）专项说明

`sm8735/xiaomi-onyx` 基于 Qualcomm SM8735（`PakalaPkg`，`silicon: Sm8750`）与 HyperOS 4 `OS4.0.4.0.XOLCNXM` 适配，复用 `haotian` / `dada` 的 NO_AVB 流程（`supports_no_avb: true`、`has_xiaomi_miproduct_noavb_patch: true`），不加载 `GlinkDxe`，`TzDxeLA.efi` 保持原厂未修改，配合 `noavb-rename` 零空洞更名分区表（`xbmeta_a` / `qvmfw_a` / `qvmfw_b`）与尾随内核使用。NO_AVB 所需的旧版 `abl` 取自 HyperOS 3 `OS3.0.11.0.WOLCNXM`（Android 16，bootloader `3.0.306.0`），仅需刷入 `abl`，无需 `xbl`。

### 硬件与固件基线

| 项目 | 参数 |
| --- | --- |
| 机型 / 代号 / 型号 | Redmi Turbo 4 Pro / `onyx` / `25053RT47C` |
| SoC / 平台包 | SM8735 / `PakalaPkg`（`silicon: Sm8750`） |
| 固件基线 | `OS4.0.4.0.XOLCNXM`（Android 17；`uefi.elf`、`vendor_boot.img`、Tuna SoC DTB） |
| 显示 | `1280x2772` AMOLED DSC VID 模式（原厂 `Panel_O10U_42_02_0a_amoled_dsc_vid.xml` / `Panel_O10U_36_02_0b_amoled_dsc_vid.xml`，已启用 `PcdPablTopSafeAreaPx = 120` 顶部安全区），控制台 `160` 列 x `145` 行，SMBIOS `Xiaomi` / `Redmi Turbo 4 Pro` / `onyx` |
| UEFI 加载窗口 / 输出镜像 | `0xFF300000`（`0x00400000`）；`uefi_onyx_nosb_v4.img`（BootImg v4，pagesize 4096，os_version 15.0.0，2026-10-01） |
| OEM 配置 | `OemPlatformLibXiaomi.inf`，`has_xiaomi_miproduct_noavb_patch: true`，`fastboot_hotkey: vol_up_down`（`SCAN_ESC`），`supports_no_avb: true` |
| 字体与未加载驱动 | 开源 `AndromedaPkg/Driver/FontDxe/FontDxe.inf` 与 36 字节开源 `ACPI/DSDT.aml` 桩；不加载 `GlinkDxe`（GUID `7942a7eb-b7d5-4e2e-b908-831e4de55b58`） |

原厂固件基线哈希：

| 文件 | SHA-256 |
| --- | --- |
| `uefi.elf` | `9421d88d633a50353e88537cc4f5404d5b96b01ba1867b90a8c5e44f4bb07498` |
| `vendor_boot.img` | `f95107c4b01912bd3921ec4224ee4fca90c7fd3d042bc7b31e046917557d154a` |
| Android DTB（`Qualcomm Technologies, Inc. Tuna SoC`） | `1fa1615fe6cfa40c99473cad9ff562a5a6eea7b30836e48a4cb75a1494e0bd35` |

新增声明与覆盖层文件：

- `config/devices/sm8735/xiaomi-onyx.json`：设备声明档案。
- `src_overlay/Platforms/PakalaPkg/Device/xiaomi-onyx/`：`DXE.dsc.inc`（65 个组件）、`DXE.inc`（65 条 INF + 72 个去重 RawFiles，连同 `uefiplat.cfg` 共 73 项）、`APRIORI.inc`（89 行）、`Defines.dsc.inc`、`PcdsFixedAtBuild.dsc.inc`（GIC `0x17100000` / `0x17180000`、ITS `0x17140000`、SM8735、`1280x2772`、`PcdABLProduct = onyx`、`PcdBootHwWdogGuard = TRUE`、`PcdPablNoAvbSupported = TRUE` 等）、`Library/PlatformMemoryMapLib/`、`Library/PlatformConfigurationMapLib/` 以及 36 字节 `ACPI/DSDT.aml` 桩与 72 字节 `DeviceTreeBlob/Linux/linux-onyx.dtb` 桩。

8 个 Post-ABL DXE 补丁偏移见上文 onyx 补丁偏移小节；补丁偏移、字节与打补丁后 SHA-256 均锁定在 `config/devices/sm8735/xiaomi-onyx.json` 的 `verify.dxe_binary_patches` 与 `firmware_extract.patched_dxe_sha256` 中，提取阶段由 `scripts/extract_dxe.py` 严格校验（含 `.reloc` 重定位碰撞检查）。

### 内存映射校验（`PlatformMemoryMapLib`）

`verify_rebuilt_images.py` 按 `verify.memory_map_checks` 校验以下 9 个区域：

| 区域 | 起始地址 / 大小 |
| --- | --- |
| Global SYNC | `0x82600000` / `0x00100000` |
| Qcom Ramoops | `0xA3500000` / `0x00400000` |
| FD Reserved I | `0xA7000000` / `0x00400000` |
| UEFI Stack | `0xA760D000` / `0x00040000` |
| Display Demura | `0xB81C0000` / `0x02C80000` |
| DXE Heap | `0xBAE40000` / `0x1D1C0000` |
| Kernel Log | `0xF3000000` / `0x00200000` |
| Display Reserved | `0xFC800000` / `0x02B00000` |
| UEFI FD | `0xFF300000` / `0x00400000` |

`PlatformConfigurationMapLib` 配置 `DloadCookieAddr = 0x01FD9000`。

### NO_AVB 静态 VBH 兜底（`no_avb_vbh`）

首次安装且 `misc + 0x3000` 尚无 `PVH2` 记录时，使用由 `OS4.0.4.0.XOLCNXM` 原厂链计算的静态基线：

- `vbmeta_chain_size`: `18432`（`vbmeta` 10176 + `boot` 2368 + `recovery` 2240 + `vbmeta_system` 3648）
- `os_version`: `245760`（15.0.0），`security_patch`: `2474`（2026-10）
- `digest_sha256`: `c20cd664c5ac8c7724b476ffe692c5afc8393fc15cfc77f85c4ebc630bc420db`

手动更换固件版本后需通过 `pabld capture-vbh` 将新原厂链写入 `PVH2` 记录，或重新生成该静态兜底。

### GPT 与旧版引导组件

旧版 `abl`（取自 `OS3.0.11.0.WOLCNXM`，用于让原厂 ABL 进入 NO_AVB 分支；仅需刷入 `abl`，无需刷 `xbl`）：

| 文件 | SHA-256 |
| --- | --- |
| `abl.elf` | `f73791ec0d8c1c1207e7cb4284ed3f8cb20744b4f95d066efd6c72b4d652a18d` |

槽位 `a` 的零空洞更名 GPT（由 `OS4.0.4.0.XOLCNXM` 的 `gpt_main4.bin` 生成）：

```bash
python3 scripts/gpt_tool.py patch <OS4.0.4.0.XOLCNXM>/images/gpt_main4.bin \
  --mode noavb-rename --slot a --fastboot-both --out-dir out/gpt_onyx
```

- `out/gpt_onyx/Fastboot_GPT_both4_A.bin`：45056 字节，`sha256 = 5cfcf5842d300d6efdb2010da22c3da59aab1f641d600d6de0f598329796ecc0`，用于原厂 Fastboot `fastboot flash partition:4` 或 EDL 写入 LUN4 PrimaryGPT；`gpt_tool.py verify` 校验通过。
- 更名内容：`vbmeta_a -> xbmeta_a`（设回非活动 TypeGUID）、`pvmfw_a -> qvmfw_a`、`pvmfw_b -> qvmfw_b`；`vbmeta_b` 保持原名与分区表项不变（跨槽 NO_AVB 时 `ShouldStripFirstStageAvb()` 已覆盖仅 `vbmeta_a` 缺失的情形）。
- `out/gpt_onyx/NoAvb_GPT_main4_A.bin` 为中间产物，不能脱离配套 `gpt_backup4` 与 `patch4_disk.xml` 直接单独刷入。

尾随内核校验（以 `OS4.0.4.0.XOLCNXM` 的 `boot.img` 为例）：BootImg v4，kernel 36,801,024 字节，无 ramdisk，尾部紧凑 AVB0 VBMeta（2368 字节）与 `AVBf` footer；`ValidateAndPlanTrailingBootImage()` 判定为可无损紧凑存储（`orig 0x231e000 + vbmeta 0x940 + footer 64 = 36,825,472` 字节），写入尾随区起始 `0x800000`，并保留紧凑 AVB 元数据供 NO_AVB KeyMint 读取公钥与 VBH。

### 刷入与启动流程要点

1. 确认当前活动槽位为槽位 A：原厂 Fastboot 下 `fastboot getvar current-slot` 应为 `a`；若为 `b`，不要在原厂 Fastboot 下直接 `fastboot --set-active=a` 切槽（小米平台直接切槽容易黑砖），请通过系统 OTA 或完整线刷官方固件把设备刷成 A 槽（官方线刷脚本末尾自带 `set_active a`）。本机型的 GPT 更名与旧版 `abl` 流程均按槽位 `a` 适配（如使用槽位 `b` 需以 `--slot b` 重新生成 GPT 并相应刷入）。
2. 刷入旧版 `abl`（`OS3.0.11.0.WOLCNXM` 的 `abl.elf`）与修补后的分区表 `Fastboot_GPT_both4_A.bin`（原厂 Fastboot 的 `fastboot flash abl` / `fastboot flash partition:4`，或 EDL 写入对应分区），无需刷 `xbl`。
3. 刷入 PABL-FB：将 `uefi_onyx_nosb_v4.img` 写入 `boot_a`（`fastboot flash boot <uefi_onyx_nosb_v4.img>` 或 EDL）。
4. 刷入尾随内核：重启进入 PABL-FB 菜单并接受首次许可协议，在 PABL-FB 的 fastboot 下执行 `fastboot flash boot <boot.img>`（等价 `kernel_boot`，自动解析活动槽位）。更新 PABL-FB 前段使用 `fastboot flash pabl_fb <uefi_onyx_nosb_v4.img>`，不会触碰尾随内核。
5. 切换默认启动目标：`fastboot oem set-primary-boot <android|esp|pabl>`，或菜单 `Toggle Primary Boot OS`（循环顺序 `Post-ABL Fastboot -> UEFI ESP -> Android (Trailing Boot)`）。立即引导 Android 使用 `fastboot oem boot-android`。
6. 默认 NO_AVB 模式下，PABL-FB 向 KeyMint 传入 `GREEN / Locked` 与原厂 VBH 链上下文，并向 bootconfig 写入 `verifiedbootstate=green`、`vbmeta.device_state=locked` 等属性；硬件实际解锁状态不变。若原 `/data` 是在解锁态（ORANGE）下初始化的，默认模式会在解密阶段失败并重启进入 recovery；此时可开启 `fastboot oem noavb-orange 1`（需解锁且 DeviceInfo 有效，并在设备端确认）以 ORANGE 上下文引导，实测可免清数据直接进系统；也可以 `fastboot -w` 清除 `metadata` / `userdata` 后重新 `fastboot oem boot-android`。当活动槽顶层 vbmeta（`xbmeta_a`）带 `VERIFICATION_DISABLED` 标志时，bootconfig 按 AOSP libavb 规范仅写入 `verifiedbootstate` 与 `keymaster`，不写入 `vbmeta.*` / `veritymode*`。
7. 默认目标为 Android 时重新进入 PABL-FB：开机过程中同时按住音量加 + 音量减。已安装 `pabl_ota_bridge` 时也可在 Android 内执行 `adb reboot pabl`。

### 验证记录

- 提取：`Extracted 64 stock DXEs (8 patched strictly by config) + 73 RawFiles + verified DTB`。
- 构建与静态校验：WSL2（Ubuntu 26.04，LLVM 14.0.6，Python 3.11.18，`build.sh --device sm8735/xiaomi-onyx`）干净构建成功；`verify_rebuilt_images.py --device-spec sm8735/xiaomi-onyx` 输出 `ALL VERIFICATION CHECKS PASSED.`（含 EXFG / FontDxe / PmicDxe / QcomChargerDxeLA 必需项、Panel RawFiles、8 个补丁后哈希、9 个内存映射区域与 SMBIOS 断言）；`init_boot` 的 `/init` 中已核对存在 `InjectMiProductMountEntries` 与 `0x0004D401` 指令对。本 PR 分支 rebase 至最新 `main` 后重新干净构建（`v3.1.0 #249`，镜像内嵌提交号 `70d47a8`，版本码与分支提交计数一致）产物为 `uefi_onyx_nosb_v4.img`（2,686,976 字节，sha256 `9bd070592da09f8ddd8562f9dc739f3aebc7bd72a1ecfceff55165781c6a6809`），`verify_rebuilt_images.py` 校验通过；此前 `v3.1.0 #244` 构建（2,686,976 字节，sha256 `e3b9959f54b6d053ba5bf71562dced4b6233446f22fe6e8bd772a01880db2c76`，仅版本号不同）已真机复测菜单、尾随引导与系统启动通过，其余实机记录基于 `v3.0.0 #236` 构建。构建输出的镜像 BootImg v4 头 cmdline 含 `pabl_fb.device=sm8735/xiaomi-onyx` 与别名列表。
- 真机（首次安装与数据解密）：按安装步骤先切到槽位 A，刷入修补后的分区表与旧版 `abl`，再刷入 PABL-FB 后成功启动菜单；尾随内核刷入成功并引导进入内核；默认 GREEN 模式下解锁态加密的 `/data` 解密失败落回 recovery；改用 `noavb-orange` 后无需清除数据，`vold` 正常解密并挂载 `/data`、`boot_completed` 约 20s 完成。`pabl_ota_bridge` 模块真机运行正常：更名分区别名（`xbmeta_a` / `qvmfw_a` / `qvmfw_b`）建立、`update_engine` 瞬态 hook 成功、VBH 记录 `live_match=YES`、`boot_a` / `init_boot_a` RO shadow 就绪；`stock/slot_a/abl` 与 `xbl` 基线缺失，增量 OTA 待补基线。
- 真机（默认 GREEN 清数据首次启动）：清除 `metadata` / `userdata` 后默认模式首次开机成功，`/proc/bootconfig` 为 `verifiedbootstate=green`、`keymaster=1`（无 `vbmeta.*` / `veritymode` 行），`/data` 正常解密挂载，KeyMint / 锁屏正常，多次重启稳定；重刷后的新系统中 `pabl_ota_bridge` 模块运行正常（`alias-map(3)`、`UpdateEngine Hook ACTIVE`、`Full OTA Ready: READY`），`Incr OTA Ready` 待导入原厂 `abl` / `xbl` 基线。
- 真机（系统兼容与全量 OTA）：`OS4.0.4.0` 官方系统与基于其底层的 `OS4.0.100.2` 移植包均可正常启动，日常使用（含 Google 服务与 Play Integrity 检查）正常；经系统更新执行全量 OTA（A→B），`pabl_ota_bridge` 接管 `update_engine` 并完成迁移，重启后活动槽切换到 B 且正常进入系统，用户数据与 Root 保留。竖屏下 v3.1 磁贴页沿用既有横向滑动条布局。
- 待补测：增量 OTA、B→A 反向 OTA 等其余 OTA 变体。

### 构建与校验

```powershell
python scripts\extract_dxe.py --device sm8735/xiaomi-onyx --firmware <path_to_onyx_images_OS4.0.4.0.XOLCNXM> --skip-if-cached
```

```bash
bash scripts/build.sh --target sm8735/xiaomi-onyx
```

```powershell
python scripts\verify_rebuilt_images.py --device-spec sm8735/xiaomi-onyx
```

## Xiaomi 12S（`sm8475/xiaomi-mayfly` / `L3S`）专项说明

`sm8475/xiaomi-mayfly` 基于 Qualcomm SM8475（Cape，复用 `WaipioPkg` / `Sm8450` 基座）与工厂固件 `FACTORY-MAYFLY-22.06.22_12.0` 适配，与 `PakalaPkg`（SM8750）机型存在以下关键差异：

### 硬件与分区差异

| 项目 | Xiaomi 12S（`mayfly` / `L3S`） |
| --- | --- |
| 机型 / 零售型号 | `mayfly` / `2206123SC`（CN） |
| SoC / 平台包 | Qualcomm SM8475（Cape）/ `WaipioPkg`（`Sm8450` 基座，`silicon_seed_from: "git_checkout"`） |
| 显示面板与控制台 | `1080x2400` AMOLED DSC CMD（`Panel_L3s_42_02_0a_amoled_dsc_cmd.xml`，已启用 `PcdPablTopSafeAreaPx = 120` 顶部安全区），`135` 列 x `126` 行 |
| 引导与系统分区 | LUN4 `boot_a/b`（192 MiB）、`vendor_boot_a/b`（96 MiB）、`recovery_a/b`（100 MiB）、`dtbo_a/b`（24 MiB）、`vbmeta_a/b`；LUN0 `misc`（4 MiB）、`logfs`（8 MiB）、`devinfo`（16 MiB）、`vbmeta_system_a/b` |
| 缺失分区 | 无 `dataext`、无 `init_boot_a/b`、无 `pvmfw_a/b`（Android 12 GKI 2.0 BootImg v4，ramdisk 位于 `boot.img` 内）；`super` 动态分区内无 `system_dlkm`（通过 `PcdPablSuperRequiredPartitions` 覆写为 `odm,product,system,system_ext,vendor,vendor_dlkm`） |
| 固件包结构 | `uefi.elf` 双内层 FV 采用 GZIP 压缩（GUID `1d301fe9-be79-4353-91c2-d23bc959ae0c`）；编译时统一使用开源 `AndromedaPkg/Driver/FontDxe/FontDxe.inf` 与 36 字节开源 `ACPI/DSDT.aml` 桩 |
| 电量计与看门狗 | 无 `EXFG` 驱动，`PmicDxe` 原生通过只读 SPMI 读取电池电压；`QcomWDogDxe` 使用 SCM/SMC ID（非 Gunyah），故 `PcdBootHwWdogGuard = FALSE` |
| BootImg 与输出 | BootImg v4（`pagesize=4096`，`os_version=12.0.0`，`os_patch_level=2022-05-01`），`uefi_mayfly_nosb_v4.img` |

### 关键内存映射与栈地址覆写

上游 `Silicon/QC/Sm8450/QcomPkg/QcomPkg.dsc.inc` 默认将 `PcdPrePiStackBase` 设为 `0x80C00000`，该地址与 `mayfly` Cape SoC 设备树中的 `no-map` 区域 `cdsp_secure_heap_region@80c00000..0x85200000` 直接冲突。`WaipioPkg/Device/xiaomi-mayfly/PcdsFixedAtBuild.dsc.inc` 在引入 `QcomPkg.dsc.inc` 之后将栈覆写回原厂 `uefiplat.cfg` 布局：

- `PcdPrePiStackBase = 0xA760D000`，`PcdPrePiStackSize = 0x00040000`
- `UEFI Stack`：内存表标签必须严格命名为 `"UEFI Stack"`（`PrePi.c` 在初始化串口与帧缓冲日志前就会断言查找该标签，不可沿用上游 `qcom-mtp8450` 的 `"Reserv UEFI Stack"`）。
- `CDSP Secure Heap`：`0x80C00000`（`0x04600000`，`MEM_RES` / `Reserv`）
- `FD Reserved I`：`0xA7000000`（`0x00400000`，`XBLCore.te` 由 `WaipioSecFinder` 解析 `SchedIntf`=`0xA703B920`、`SecDtb`=`0xA703B0C8`）
- `Display Reserved`：`0xB8000000`（`0x02B00000`）
- `TZApps Reserved`：`0xEA000000`（`0x0A600000`，覆写原厂 `uefiplat.cfg` 静态下限 `0x07400000` 以覆盖实机 XBL `RAM Partitions` 排除的完整 `0xEA000000..0xF4600000` 166 MiB TZApps/XPU 空洞；同时将 `HYP`、`CDSP Secure Heap`、`VM PIL`、`TZ QTEE`、`HYP Reserved` 等 `no-map` 区域统一标记为 `UNCACHED_UNBUFFERED_XN` 避免推测预取）
- `Kernel Log`：`0xF7E00000`（`0x00200000`，位于实机 XBL 开放的 `0xF4600000..0x100000000` 可用 DDR 内，避免落入 `0xEA000000..0xF4600000` TZApps 空洞导致 `InitializeSharedUartBuffers()` 早期 Stage-2/XPU 异常）
- `DXE Heap`：`0xF8000000`（`0x07C00000`）
- `UEFI FD`：`0xFFC00000`（`0x00400000`）

同时在 `src_overlay/Silicon/QC/Sm8450/` 覆盖了上游两处不兼容 Post-ABL 的早期初始化代码：

- `PlatformPrePiLib`（`PlatformUtils.c` / `PlatformPrePiLib.inf`）：移除 `PlatformInitialize()` 中在 `PrePiMain()` 之前调用的 `MmuDetach()`（上游 `Sm8450` 未配置 `PcdSMMUSIDsToKeep`，会直接触发 APPS SMMU 异常或卸载显示/存储/USB 流），改为与 `Sm8750` 一致的空实现。
- `PlatformPeiLib.c`：将 `InstallPlatformHob()` 中硬编码的 `Data3 = 0xE3414000`（落入 `mayfly` 的 `no-map` `trust_ui_vm_region@e0b00000..0xe55f3000`）改为 `(UINTN)PcdGet64(PcdFvBaseAddress)`（`0xFFC00000`）。

### 非 NO_AVB 机型参考实现（TA 加载补丁、关闭 RPMB 读写与强制 AVB2 透传）

`sm8475/xiaomi-mayfly` 是本仓库首个不支持 NO_AVB（无法移除 `vbmeta_a`、原厂 ABL 移交前已完成 TZ 封锁）机型的标准参考实现，目标场景为在已解锁或宽容内核环境下通过 AVB2 透传引导无 AVB 签名内核与 DSU。后续移植同类非 NO_AVB 设备可直接对照以下三部分配置：

1. 补丁或省略 Post-ABL 下受 TZ 封锁限制的 TA 加载调用：
   - 原厂 ABL 在非 NO_AVB 流程下进入内核前已经向 TZ 发送 milestone 锁定安全世界，Post-ABL 阶段再通过 `QseeCom` 加载 TA 会直接返回失败（`QseeAppStartSyscall Failed 1` / `Status = 0x1`）并触发 `ASSERT QseeComDxe.c +212`。
   - `mayfly` 移除了仅服务 `DisplayDxe` Demura 且会尝试加载 `featenabler` TA 的 `FeatureEnablerDxe`（GUID `1c04f529-0612-4319-9315-b2e75c16810a`），并对 `TzDxeLA.efi`（`@0x03004 -> 11000014`）打补丁跳过 `cmnlib` / `uefisecapp` / `Keymaster` TA 自动加载分支，同时保留 `gQcomQseecomProtocolGuid` 注册与 `gQseeComInitialized = 1` 以便其他驱动正常初始化。
2. 彻底关闭全部 RPMB 相关读写操作与界面信息展示：
   - 在设备档案中设置 `oem_profile.supports_no_avb: false`，并在 `PcdsFixedAtBuild.dsc.inc` 设置 `PcdPablNoAvbSupported|FALSE`。
   - Fastboot UI 与按键层（`FastbootMenu.c`、`MenuKeysDetection.c`）：隐藏主菜单中的 `RPMB Operations >` 入口、隐藏 Device Info 面板中的 `Secure Boot` 与 `Device State` 行，并屏蔽全部 RPMB 子菜单与按键操作分支。
   - Fastboot 命令与变量层（`FastbootCmds.c`）：不发布 `rollback-index:*` 与 `allow-rpmb-operations` 变量，在 `oem devinfo` 中省略解锁状态与 RPMB 允许状态行，并对 `oem allow-rpmb-operations`、`oem clearindex`、`oem rpmb-info`、`oem unlock-go` 及 `flashing unlock/lock/unlock_critical/lock_critical/get_unlock_ability` 统一返回不支持错误（在编译期死代码消除 RPMB 读写与回滚清零路径）。
3. 强制锁定 AVB2 透传并按机型裁剪 `super` 健康检查：
   - AVB2 透传默认且强制锁定开启，`fastboot oem avb2-passthrough 0`、`fastboot oem noavb-orange 1` 会被拒绝；`LoadImageAndAuth()` 返回 `EFI_SECURITY_VIOLATION`，`ShouldStripFirstStageAvb()` 恒为 `FALSE`，`fastboot getvar noavb-supported` 返回 `no`。
   - `LoadImageAvb2Passthrough()` 通过 `LoadImageNoAuth()` 加载尾随或 `fastboot boot` 传入的无签名 `boot.img`、`vendor_boot` 与 `dtbo`，跳过 KeyMint/SPU/FRS/Milestone 二次注入，并原样合并透传原厂 ABL 的 FDT、cmdline 与 bootconfig，保留 `boot.img` cmdline 中的宽容参数以兼容 DSU 测试。
   - 针对本机 `super` 动态分区中不含 `system_dlkm` 的情况，通过 `gQcomTokenSpaceGuid.PcdPablSuperRequiredPartitions|"odm,product,system,system_ext,vendor,vendor_dlkm"` 按机型声明必检分区清单。

### Redmi K90 Ultra（`warsaw`）按 haotian 的 NO_AVB 流程适配

`warsaw` 复用 `xiaomi-haotian` 的 NO_AVB 适配流程，关键配置：

- `config/devices/sm8750/xiaomi-warsaw.json`：`oem_profile.supports_no_avb: true`、`has_xiaomi_miproduct_noavb_patch: true`，`verify.omitted_dxe_guids` 仅保留 `GlinkDxe` 与 `QRKSDxe`。
- `PcdsFixedAtBuild.dsc.inc`：不覆盖 `PcdPablNoAvbSupported`，沿用平台默认启用 NO_AVB。
- `TzDxeLA.efi` 使用原厂未修改的二进制；8 个 warsaw Post-ABL DXE 补丁保持既有 warsaw 偏移（见上文 warsaw 补丁偏移）。
- 配合 NO_AVB 零空洞更名分区表使用（`gpt_tool.py` `noavb-rename` 生成 `xbmeta_a` / `qvmfw_a` / `qvmfw_b`），不要求原厂 `vbmeta_a` / `pvmfw_*`。

### Xiaomi 12S（`mayfly` / `FACTORY-MAYFLY-22.06.22_12.0`）DXE 补丁偏移（共 8 个驱动）

不加载 `GlinkDxe`、`DisplayDxe` 与 `FeatureEnablerDxe`（`FeatureEnablerDxe` 仅服务 `DisplayDxe` Demura 且会在 TZ 封锁后尝试加载 `featenabler` TA）；所有 17 处补丁已通过 `.reloc` 冲突校验（零冲突）：

- `ClockDxe.efi`（`@0x0BF08 -> 4b000014`）：跳过 `Clock_InitTarget` 中重复的 DCD 依赖开关序列（`ClockDCDEnableDependencies` -> `0xd53c` -> `ClockDCDDisableDependencies`），防止 Post-ABL 再次关闭 `disp_cc_mdss_rscc_ahb_clk`（`0x0AF0C00C`）导致原厂 ABL 维持的 MDSS RSCC / DSI Auto-Refresh 停止刷新。
- `SPMIDxe.efi`（`@0x01554 -> 00008052c0035fd6`、`@0x02E80 -> 00008052c0035fd6`）：拦截 `ReadModifyWriteLongByte` 写路径并跳过 SPMI 通道二次初始化循环。
- `QcomWDogDxe.efi`（`@0x02340 -> 00008052c0035fd6`）：跳过 Post-ABL 二次看门狗初始化。
- `UFSDxe.efi`（`@0x09970 -> 210080d20e050094`、`@0x0F8FC -> e00313aa01008052dbfcff9703000014`、`@0x0F914 -> e00313aad6f9ff97`、`@0x168EC -> 00008052c0035fd6`）：保留原厂 ABL UFS 控制器状态，并在尝试退出 Hibern8 后立即调用 `ufs_utp_clear_uic_err`（`0xe070`）清除已唤醒链路下残留的 `IS.UE` / `UECDME` 状态位，同时跳过 `ExitBootServices` 去初始化。
- `TzDxeLA.efi`（`@0x03004 -> 11000014`）：保留 `gQcomQseecomProtocolGuid` 注册与 `gQseeComInitialized = 1`，跳过 Post-ABL 下必然被 TZ 拒绝的 `cmnlib` / `uefisecapp` / `Keymaster` TA 自动加载及 `ASSERT QseeComDxe.c +212`。
- `UsbConfigDxe.efi`（`@0x03FDC -> 96000014`、`@0x05328 -> 0e000014`）：跳过二次 HAL IOMMU 配置及 `ExitBootServices` 时的 USB0 停止/分离。
- `PmicDxe.efi`（`@0x0E2D4 -> 00008052c0035fd6`、`@0x1AF34 -> 00008052c0035fd6`）：跳过 `pm_post_pmic_initialization` 并拦截 SPMI 长写包装函数（无需 `EXFG` 跳板，保留 PM8350B QBG `ACC0` 原生只读 SPMI 电压采样）。
- `QcomChargerDxeLA.efi`（`@0x0803C -> 88018052080000b9e0031faac0035fd6`、`@0x0D148 -> 096a9852090000b9f3031faa3d000014`、`@0x0D5B8 -> e0031faa`、`@0x0D5BC -> 22038052`）：在 `ChargerPlatform_GetProjectType`（`0x803c`）直接返回 `EFI_PROJECTINFO_TYPE_L3S`（`12`）以匹配 `QcomChargerCfg.cfg` 的 `[PlatformL3S]` 段而无需加载依赖 VADC/SMEM 的 `ProjectInfoDxe`；在 `ChargerLibTarget_GetBatteryID`（`0xD148`）跳过依赖 SPMI 写的 `BATT_ID_OHMS` VADC 转换并返回常规电池默认阻值 `50000` Ω，同时跳过 `BATT_THERM` ADC 读取并固定返回 `25` °C，使 `ChargerExDxe` 得以返回 `PmicFgProtocol` 通过只读 SPMI 读取的真实 PM8350B QBG `VBatt`。

> [!CAUTION]
> **由于 `QcomChargerDxeLA.efi` 的 `BATT_THERM` 温度采样已被补丁替换为恒定返回 `25` °C，Post-ABL UEFI / Fastboot 运行期间软件层无法感知真实电池温度，UEFI 阶段的软件过温与低温充电保护处于失效状态。严禁在高温、低温、散热不良或无人值守状态下长时间停留在 Post-ABL UEFI / Fastboot 界面连接电源或充电，否则可能因电池异常发热引发鼓包、热失控起火、永久损坏硬件甚至造成人身伤害事故。**

### 构建与验证状态

```powershell
python scripts\extract_dxe.py --device sm8475/xiaomi-mayfly --firmware <path_to_FACTORY-MAYFLY-22.06.22_12.0> --skip-if-cached
```

```bash
bash scripts/build.sh --target sm8475/xiaomi-mayfly --clean
```

```powershell
fastboot boot output/target/product/sm8475/xiaomi-mayfly/nosb_debug/images/uefi_mayfly_nosb_v4.img
```

已实机验证（HyperOS `OS3.0.3.0.VLTCNXM`，全部核心功能确认工作正常）：

- 真机 `fastboot boot` 引导进入 PABL-FB 菜单，已关闭冗余调试日志，画面显示与按键交互正常。
- `PcdPablSuperRequiredPartitions`（无 `system_dlkm`）下 `super` 健康检查与 `fastboot oem super-partition-state` 正常通过。
- 非 NO_AVB 模式下 `RPMB Operations >`、`Secure Boot`、`Device State` 已隐藏，全部 RPMB 读写与查询命令已禁用。
- 经 `QcomChargerDxeLA` `@0x0803C` / `@0x0D148` / `@0x0D5B8` 补丁后，PM8350B QBG 实时电池电压显示与 `fastboot getvar battery-voltage` 正常工作。
- USB Fastboot 通信、`logfs` 日志留存与 AVB2 透传尾随引导进入 Android 均确认正常工作。
