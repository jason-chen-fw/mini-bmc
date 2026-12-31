# 除錯紀錄：IPMI 有事件紀錄，Redfish 和 WebUI 卻是空的

- 日期：2026-12-31
- 環境：QEMU 模擬 Romulus（AST2500），OpenBMC 官方映像檔 3.2.0-dev-485-g1ad0ef930f

## 摘要

同一台 BMC，`ipmitool sel list` 有事件紀錄，WebUI 的 Event logs 卻是 0 筆。原因是兩個介面的資料來源不同：IPMI 讀 D-Bus 上的紀錄，而這個版本的 bmcweb 讀的是 `/var/log/redfish` 檔案，這個檔案並不存在。

## 現象

`ipmitool sel list` 列得出 12/28 之後的多筆事件（見 [SEL 查詢結果](ipmi-sdr-sel-fru.md)），但 WebUI 顯示 `0 items`。

![WebUI 的 Event logs 是空的](images/15-webui-event-logs-empty.png)

## 調查

### 1. 是不是網頁的問題？

WebUI 的資料來自 Redfish，所以跳過網頁，直接查同一個位址：

```bash
curl -sSk -u root:0penBmc \
  https://127.0.0.1:2443/redfish/v1/Systems/system/LogServices/EventLog/Entries
```

![Redfish 回傳 0 筆](images/16-redfish-eventlog-empty.png)

Redfish 正常回應，但 `Members` 是空的。網頁只是照實顯示，問題在更下層。

### 2. 紀錄到底在哪裡？

進到 BMC，分別檢查兩個可能的來源：

```bash
busctl tree xyz.openbmc_project.Logging --no-pager
ls -l /var/log/redfish
```

![D-Bus 有 24 筆紀錄，/var/log/redfish 不存在](images/17-dbus-logging-entries.png)

D-Bus 上有 24 筆紀錄，`/var/log/redfish` 不存在。

### 3. 為什麼 bmcweb 不讀 D-Bus？

查映像檔對應版本（commit `1ad0ef930f`）的原始碼：

- bmcweb 的編譯選項 [`redfish-dbus-log`](https://github.com/openbmc/bmcweb/blob/ad7521688021ca376eef2cd30ed4331ef9cea454/meson.options) 決定 EventLog 的來源，預設是 `disabled`，此時讀取 `/var/log` 底下的 redfish 檔案
- IBM 的共用設定層 `meta-ibm/meta-common` 有開啟這個選項，但 Romulus 的 [`bblayers.conf`](https://github.com/openbmc/openbmc/blob/1ad0ef930f83b4f8c5c3bb75746e005ea0d6249a/meta-ibm/meta-romulus/conf/templates/default/bblayers.conf.sample) 沒有包含這一層

### 4. 驗證：改變資料來源，看結果會不會跟著變

如果 bmcweb 真的讀 `/var/log/redfish`，手動寫入一筆測試紀錄後，WebUI 就應該出現它：

```bash
echo "$(date -u +%Y-%m-%dT%H:%M:%S+00:00) OpenBMC.0.5.SensorThresholdCriticalHighGoingHigh,TEST_CPU_Temp,95,90" >> /var/log/redfish
```

![寫入測試紀錄後，WebUI 出現 1 筆 Critical](images/18-webui-test-entry.png)

WebUI 從 0 筆變成 1 筆，Health 也從正常變成異常，證實資料來源就是這個檔案。`TEST_CPU_Temp` 是手動寫入的測試資料，不是真的感測器事件。

## 原因

```
ipmitool sel list → IPMI 服務 → D-Bus 上的紀錄       → 有資料
WebUI → Redfish   → bmcweb   → /var/log/redfish 檔案 → 檔案不存在，0 筆
```

紀錄沒有遺失，是兩個介面讀不同的來源。

## 可能的解法（尚未實作）

在 Romulus 的 bmcweb 設定加入 `redfish-dbus-log`，重新編譯映像檔，讓 Redfish 也讀 D-Bus。這需要用 Yocto 建置來驗證。

## 學到什麼

- 介面回傳「沒有資料」，不代表真的沒有事件，要確認它讀的是哪個來源
- 找到可能的原因後，要設計實驗驗證，不要停在「看起來像」
- 從最外層開始，一層一層跳過去查：WebUI、Redfish、D-Bus
- 同一套程式碼，不同機器的編譯設定會讓行為不一樣

## 備註：WebUI 的執行方式

這個映像檔的套件清單沒有 `webui-vue`，直接開首頁會得到 404，所以另外在本機執行 [webui-vue](https://github.com/openbmc/webui-vue) 並連到 QEMU 裡的 BMC。
