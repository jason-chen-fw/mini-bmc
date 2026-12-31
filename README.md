# mini-bmc

學習 BMC（Baseboard Management Controller）韌體的實作紀錄：C 語言練習、用 QEMU 操作與除錯 OpenBMC，以及之後在 Raspberry Pi 上的感測器實作。

## 目前進度

| 項目 | 狀態 |
| --- | --- |
| C 語言練習（指標、位元運算、struct、linked list、函式指標） | 進行中 |
| 在 QEMU 上執行 OpenBMC，用 Redfish / IPMI / D-Bus 查詢與除錯 | 完成 |
| Raspberry Pi 透過 I2C 讀取 MCP9808 溫度感測器 | 尚未開始 |

## OpenBMC on QEMU

用 QEMU 模擬 Romulus（ASPEED AST2500）板子，執行 OpenBMC 官方映像檔。

![連到模擬 BMC 的 OpenBMC WebUI](docs/images/14-webui-overview.png)

這個映像檔沒有內建 WebUI，圖中是另外執行 [webui-vue](https://github.com/openbmc/webui-vue) 連到 QEMU 裡的 BMC。
```
① 外部工具      curl、WebUI     ipmitool
                  │ HTTPS          │ UDP
② 對外窗口      bmcweb          IPMI 服務
                （Redfish）        │
                  └──── D-Bus ─────┘
                          │
③ 服務          狀態管理、感測器、事件紀錄
                          │
④ 硬體          kernel driver → I2C / ADC / FSI → 感測器、電源
```

QEMU 只模擬 BMC 這一側，沒有模擬主機，所以主機端的感測器沒有讀值。

啟動：

```bash
qemu-system-arm -m 256 -M romulus-bmc -nographic \
  -drive file=obmc-phosphor-image-romulus.static.mtd,format=raw,if=mtd \
  -net nic \
  -net user,hostfwd=tcp:127.0.0.1:3222-:22,hostfwd=tcp:127.0.0.1:2443-:443,hostfwd=udp:127.0.0.1:2623-:623,hostname=qemu
```

查詢（帳號密碼是 OpenBMC 公開的預設值，只用在本機模擬環境）：

```bash
# Redfish：查 BMC 本身
curl -sk -u root:0penBmc https://127.0.0.1:2443/redfish/v1/Managers/bmc

# IPMI：查主機電源狀態
ipmitool -I lanplus -C 17 -H 127.0.0.1 -p 2623 -U root -P 0penBmc chassis status

# D-Bus：在 BMC 裡直接向狀態服務查電源狀態
busctl get-property xyz.openbmc_project.State.Chassis \
  /xyz/openbmc_project/state/chassis0 \
  xyz.openbmc_project.State.Chassis CurrentPowerState
```

![OpenBMC 開機到登入畫面](docs/images/01-openbmc-boot.png)

### 除錯紀錄

- [PowerState 顯示 On，主機卻沒起來](docs/debug-host-power-on.md)：從 Redfish 狀態、journalctl 追到 FSI 偵測不到主機處理器
- [IPMI 有事件紀錄，Redfish 和 WebUI 卻是空的](docs/debug-event-log-mismatch.md)：從 WebUI 查到 Redfish、D-Bus，再找到 bmcweb 的編譯設定
- [用 IPMI 查 SDR、SEL、FRU](docs/ipmi-sdr-sel-fru.md)：判讀結果，並查證 SEL 裡的 hardware failure 是什麼意思

## C 語言練習

程式在 [`c-practice/`](c-practice/)。

| 檔案 | 主題 |
| --- | --- |
| hello | 環境確認 |
| day01–day04 | 指標、陣列、字串 |
| day05 | 位元運算 |
| day06 | struct 與記憶體對齊 |
| day07–day08 | linked list 走訪、malloc / free |
| day09 | 刪除節點 |
| day10 | 反轉 linked list |
| day11 | 函式指標：用同一個介面讀不同感測器 |
| day12 | callback：過熱時執行不同動作 |

編譯時開啟警告和 AddressSanitizer，用來檢查記憶體錯誤：

```bash
gcc -Wall -g -fsanitize=address c-practice/day10.c -o day10.out && ./day10.out
```

## 學習日誌

學習過程的紀錄在 [`logs/`](logs/)。
