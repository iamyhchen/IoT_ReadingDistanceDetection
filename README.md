# 閱讀距離提醒

使用 Realtek AMB82-MINI（RTL8735B）與 HC-SR04。電腦與開發板連上同一個區域網路後，瀏覽器每約 0.3 秒向板子讀取距離。

| 距離 d | 網頁狀態 |
| --- | --- |
| d ≥ 60 cm | 閱讀距離良好 |
| 45 cm ≤ d < 60 cm | 閱讀距離稍近 |
| d < 45 cm | 閱讀距離過近 |

回波逾時或超出模組的 2–400 cm 量測範圍時，網頁顯示「未取得有效距離」。網路請求失敗時顯示「連線中斷，正在重試」。

## 2020 款 HC-SR04 接線

照片中的板背可見 `2020`、`RCWL-9300D` 和 `R4/IIC`、`R5/UART`，符合 2020 款 HC-SR04 系列。手冊列出 3–5.5 V 供電，R4、R5 空焊時預設使用 Trig/Echo 模式。使用 **3.3 V 供電**可用以下接法。 [2020 款原廠手冊](https://akizukidenshi.com/goodsaffix/hc-sr04_v20.pdf)

| 照片由上往下 | AMB82-MINI |
| --- | --- |
| Gnd | GND |
| Echo | 腳 5（PF12） |
| Trig | 腳 4（PF11） |
| Vcc | VDD33（3.3 V） |

先拔掉 USB。若兩塊板都有公排針，用四條母對母杜邦線即可直接連接。使用此接法時，感測器的 Vcc 接 **VDD33**。若改用 5 V 供電，Echo 須經下方的分壓電路。

## 標準 5 V HC-SR04 接線

準備 AMB82-MINI、HC-SR04、1 kΩ 和 2 kΩ 電阻各一顆、杜邦線、麵包板和 USB 資料線。先拔掉 USB，再依板上絲印接線。

```text
AMB82-MINI                    HC-SR04
V_USB (5 V) ───────────────── VCC
GND ───────────────────────── GND
4 (PF11) ──────────────────── TRIG

                              ECHO
                                │
                              [1 kΩ]
                                │
5 (PF12) ───────────────────────●
                                │
                              [2 kΩ]
                                │
                               GND
```

- 使用 USB 供電時，從板上的 `V_USB` 接到感測器 `VCC`。兩塊板與下方 2 kΩ 電阻共用 GND。
- `4` 和 `5` 是 Arduino 腳號，分別對應 `PF11`、`PF12`。
- **Echo 必須經分壓後再接到腳 5。** 從 Echo 先接 1 kΩ，再把 1 kΩ 與 2 kΩ 的交點接到腳 5。2 kΩ 另一端接 GND。Echo 為 5 V 時，交點電壓約為 `5 × 2 / (1 + 2) = 3.33 V`。
- 感測器固定在螢幕上緣中央，兩個圓形探頭朝向臉部。讓探頭正面接近平行於臉面，並盡量與螢幕表面在同一平面。若平直安裝時波束越過頭頂，可微調角度。HC-SR04 量到的是探頭到反射物的距離，桌沿、手或其他物品進入波束也會影響讀值。

[Realtek 腳位與 Arduino 設定](https://www.amebaiot.com.cn/en/amebapro2-amb82-mini-arduino-getting-started/) · [Realtek HC-SR04 接線範例](https://ameba-doc-arduino-sdk.readthedocs-hosted.com/en/latest/ameba_pro2/amb82-mini/Example_Guides/GPIO/Measure%20Distance%20HCSR04%20Ultrasonic.html)

## 上傳及使用

1. 在 Arduino IDE 的偏好設定中加入下列「額外的開發板管理員網址」，然後在開發板管理員安裝 Realtek AmebaPro2。

   ```text
   https://github.com/ambiot/ambpro2_arduino/raw/main/Arduino_package/package_realtek_amebapro2_index.json
   ```

2. 開啟 `ReadingDistance/ReadingDistance.ino`，填入 `ssid` 和 `password`。選擇 **AMB82-MINI**，使用板上標示 **CH340** 的 USB 插孔連接電腦，選擇對應的 COM 埠。
3. 按住 **BOOT／LOAD**，按一下 **RESET**，再放開 **BOOT／LOAD** 進入燒錄模式。按 Arduino IDE 的「上傳」，完成後按 **RESET** 啟動程式。
4. 在 Arduino IDE 開啟序列監控視窗並設為 **115200 baud**。將電腦連上同一個區域網路，在瀏覽器輸入序列監控視窗印出的 `http://<板子的 IP>`。
5. 先用平整紙板正對探頭，在約 40、50、65 cm 各測一次，確認依序顯示過近、稍近、良好，再換成實際坐姿。若讀不到有效距離，先查 5 V、共地、Echo 分壓交點和探頭方向。

開發板送出約 12 µs 的 Trig 脈波，量測 Echo 高電位的時間，再除以 58 換算為公分。網頁和 `/api/distance` 都由板子提供。網頁根據 API 回傳的公分數更新文字與顏色。
