# 用 IPMI 查 SDR、SEL、FRU

- 日期：2026-12-31
- 環境：QEMU 模擬 Romulus（AST2500），OpenBMC 官方映像檔，主機為關機狀態

| 名稱 | 用途 | 指令 | 這次的結果 |
| --- | --- | --- | --- |
| SDR | 感測器資訊與目前讀值 | `sdr list` | 有清單，主機端感測器沒有讀值 |
| SEL | 過去發生的事件 | `sel list` | 有紀錄 |
| FRU | 可更換零件的廠牌、型號、序號 | `fru print` | 有清單，找不到資料 |

三個指令前面都要加上連線參數：

```bash
ipmitool -I lanplus -C 17 -H 127.0.0.1 -p 2623 -U root -P 0penBmc sdr list
```

## SDR：感測器

![sdr list 的結果](images/11-ipmi-sdr-list.png)

CPU、記憶體等主機端感測器都是 `disabled / ns`（沒有讀值）。感測器名稱寫在韌體的設定檔裡，所以硬體不存在時仍會列出，但 QEMU 沒有模擬主機，讀不到數值。

`ns` 不等於感測器故障，要先確認主機有沒有開機。

## SEL：事件紀錄

![sel list 的結果](images/12-ipmi-sel-list.png)

紀錄寫著 `Undetermined system hardware failure`，看起來像硬體故障，所以做了確認：

1. 比對時間：12/28 07:50:35 和 07:50:53（UTC）這兩筆，和 BMC 狀態服務啟動、進入 Ready 的 log 是同一秒
2. 查開發者說明：OpenBMC 的紀錄如果沒有對應的 IPMI 事件類型，都會[顯示成這一句](https://lists.ozlabs.org/pipermail/openbmc/2021-June/026803.html)

判斷：這兩筆比較可能是 BMC 啟動過程的紀錄，不是真的硬體故障。這一句本身不能當作故障的證據，要看同一時間的 log。

## FRU：零件資料

![fru print 的結果](images/13-ipmi-fru-print.png)

顯示 `Device not present`。推測是因為主機端零件沒有被模擬，所以沒有資料可讀。在實體機器上看到同樣訊息，應該依序檢查零件是否插好、I2C 是否讀得到 EEPROM、EEPROM 是否有寫入資料。

## 直接從 D-Bus 查

![用 busctl 查電源狀態](images/10-dbus-power-state.png)

Redfish 和 IPMI 服務都透過 D-Bus 取得電源狀態。如果 Redfish 的值不對，可以用 `busctl` 直接問狀態服務，分辨問題在對外介面還是底層服務。
