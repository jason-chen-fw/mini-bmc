# 除錯紀錄：PowerState 顯示 On，主機卻沒起來

- 日期：2026-12-29
- 環境：QEMU 8.2.2 模擬 Romulus（AST2500），OpenBMC 官方映像檔

## 摘要

用 Redfish 送出開機命令後，PowerState 最後顯示 On，但主機其實沒有啟動。BMC 透過 FSI 偵測不到主機處理器，自動重試後停在 Quiesced。

## 現象

送出 `ResetType: On` 後，PowerState 依序是 PoweringOff、Off、On，IPMI 也顯示電源是 on。

![送出開機命令後的狀態變化](images/07-redfish-power-on.png)

不合理的地方：主機本來就是關的，為什麼會先出現 PoweringOff？

## 調查

### 1. 看狀態服務的 log

```bash
journalctl --no-pager -u "xyz.openbmc_project.State.*" | grep -E "Change to|request|boot count|BOOTCOUNT|quiesce"
```

主機沒有起來，BMC 自動重試，次數用完後進入 Quiesced。再從外部查 Redfish，PowerState 是 On，但 Status.State 是 Quiesced，和 log 一致。

![log 與 Redfish 都顯示 Quiesced](images/08-quiesced-root-cause.png)

### 2. 找出失敗的服務

```bash
systemctl --failed --no-pager
journalctl --no-pager -u "fsi-scan*" -u "start_host*" | grep -v "pids.max" | head -n 40
ls /sys/bus/fsi/devices/
```

fsi-scan 先失敗，start_host 接著失敗，而且 FSI 底下沒有任何裝置。

![fsi-scan 失敗，FSI 裝置清單是空的](images/09-fsi-no-host-processor.png)

## 時間軸（UTC）

| 時間 | 事件 |
| --- | --- |
| 06:28:17 | fsi-scan 失敗：Failed while detecting the master processor |
| 06:28:20 | start_host 失敗 |
| 06:28:21 | 主機被判定為 off，BMC 自動重試 |
| 06:28:36 | 重試前先斷電，外部看到 PoweringOff |
| 06:28:43 | 主機狀態變成 Off |
| 06:28:44 | 重試次數用完，進入 Quiesced |

## 原因

BMC 透過 FSI（IBM POWER 平台上，BMC 存取主機處理器的介面）找不到處理器，所以無法啟動主機。

這和 QEMU 的支援範圍一致：QEMU 在 2024 年 2 月把 [FSI 模型接到 AST2600](https://www.mail-archive.com/qemu-commits@nongnu.org/msg10625.html)，而 [Romulus 使用 AST2500](https://www.qemu.org/docs/master/system/arm/aspeed.html)。這一點是查文件得出的判斷，沒有在實體機器上驗證。

## 學到什麼

- 命令被接受，不等於動作真的完成
- PowerState 只反映電源；要判斷主機狀態，得一起看 Status.State 和 log
- 要找讓流程停下來的錯誤，不一定是最早出現的那個
- 我一開始兩次判斷都錯，最後是 log 推翻了猜測
