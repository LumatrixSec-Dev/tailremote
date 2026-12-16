<div align="center">

<br />

<img src="docs/assets/logo.png" width="88" height="88" alt="TailRemote" />

# TailRemote

**最快的遠端桌面。0.5 MB 原生主機端（macOS · Windows · Omarchy），超低延遲、絲滑流暢，透過 Tailscale 與區域網路連線。**

[在實測中勝過 Parsec、Moonlight、RDP、RustDesk、TeamViewer、AnyDesk 等工具 →](https://tailremote.com/blog/fastest-remote-desktop-benchmark)

**[官方網站](https://tailremote.com/zh-tw)** &nbsp;·&nbsp; **[文件](https://tailremote.com/zh-tw/docs)** &nbsp;·&nbsp; **[SKILL.md](SKILL.md)** &nbsp;·&nbsp; **[贊助支持](https://buymeacoffee.com/lewisorton)**

<sub>
<b>繁體中文</b> ·
<a href="docs/i18n/README.en.md">English</a> ·
<a href="docs/i18n/README.zh-CN.md">简体中文</a> ·
<a href="docs/i18n/README.ja.md">日本語</a> ·
<a href="docs/i18n/README.ko.md">한국어</a> ·
<a href="docs/i18n/README.de.md">Deutsch</a> ·
<a href="docs/i18n/README.fr.md">Français</a> ·
<a href="docs/i18n/README.es.md">Español</a> ·
<a href="docs/i18n/README.pt.md">Português</a>
</sub>

<br /><br />

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/assets/hero-dark.svg" />
  <source media="(prefers-color-scheme: light)" srcset="docs/assets/hero-light.svg" />
  <img src="docs/assets/hero-dark.svg" width="900" alt="TailRemote: 小於 0.5 MB 的 macOS、Windows 與 Omarchy (Arch Linux · Hyprland) 原生主機端，透過 P2P WebRTC 向任意瀏覽器串流 120fps 硬體 HEVC" />
</picture>

</div>

<br />

> 現代瀏覽器早已原生支援 WebRTC 硬體 HEVC 解碼，你的裝置之間也早有加密的 WireGuard 通道。但遠端桌面軟體仍然要求安裝上百 MB 的 Electron 客戶端、註冊雲端帳號與第三方中繼伺服器。
>
> **TailRemote 就是那塊缺失的 0.5 MB 原生主機端。** 在 macOS、Windows 或 Omarchy（Arch Linux · Hyprland）上安裝後，用任意電腦、iPad 或手機瀏覽器開啟連結或掃描 QR Code 即可直連 - 最高 120fps，點對點 P2P。

<br />

## 功能說明

TailRemote 由兩部分組成：安裝在**被控制電腦**上的極小型原生**主機端**，以及在任何裝置的**瀏覽器**中直接開啟的**檢視端**。兩者透過 WebRTC 點對點直連，不經過任何雲端伺服器。

### 主機端（被控制的電腦）

| 功能 | 說明 |
| :--- | :--- |
| **三平台原生主機端** | 支援 macOS 13.0+（Apple Silicon）、Windows 10 / 11（x64）與 Omarchy（Arch Linux · Hyprland，x86_64）；安裝檔僅約 0.5 MB，無 Electron、WebView、FFmpeg 或額外執行期 DLL。 |
| **硬體加速影像串流** | 以 HEVC / H.264 硬體編碼（macOS `VideoToolbox`、Windows NVIDIA NVENC / AMD AMF / Intel QuickSync、Linux VA-API / NVENC），最高可達 120fps；在沒有 GPU 的 Windows 虛擬機上會自動退回軟體擷取與 H.264 編碼。 |
| **遠端音訊** | 以 Opus 128 kbps 立體聲同步傳送電腦聲音（macOS 使用 `AudioToolbox`，Windows / Linux 使用內建 `TailOpus`，Linux 透過 PipeWire 擷取）。 |
| **多螢幕與虛擬顯示器** | 可切換多個實體螢幕並在新分頁中同時開啟；無螢幕的 Mac 可建立 HiDPI Retina 虛擬顯示器，Windows 可一鍵安裝簽章虛擬顯示器驅動，Hyprland 支援 `--headless` 虛擬顯示器；「匹配螢幕」可依檢視端尺寸建立 1:1 解析度。 |
| **遠端解鎖** | 透過選用的本機背景服務（macOS `SMAppService` LaunchDaemon / Windows Service），可遠端操作鎖定畫面、回應 UAC 提示，並在 Windows 上傳送 Ctrl+Alt+Del。 |
| **Windows HDR 色調映射** | 自動以 FP16 擷取 Windows HDR 桌面並轉換為 BT.709 SDR，避免顏色泛白。 |
| **網路喚醒（Wake-on-LAN）** | 可從控制面板、瀏覽器檢視端或 `tailremote wake` 指令喚醒休眠中的電腦；若不在同一個區域網路，會自動透過 Tailnet 上同網段的線上節點中繼喚醒封包。 |
| **桌面控制面板** | macOS 選單列 / Windows 系統匣 / Omarchy 原生 Wayland Hub 介面，顯示連線網址、QR Code、權限狀態與連線中的工作階段，並提供一鍵授權、開機自動啟動與自動更新。 |

### 瀏覽器檢視端（控制端裝置）

| 功能 | 說明 |
| :--- | :--- |
| **免安裝、任意瀏覽器** | 在電腦、iPad 或手機上開啟網址或掃描 QR Code 即可連線，不需安裝任何 TailRemote 檢視端 App；在 macOS / Windows 上可用 Chrome 無邊框視窗開啟，獲得最佳 HEVC 體驗。 |
| **串流模式** | **`Maxxing`**：盡可能以最清晰畫質與最流暢幀率串流；**`Data Saver`**：適合行動網路或計量連線，節省頻寬。並可即時檢視位元率、幀率與連線診斷資訊。 |
| **顯示控制** | 切換螢幕、調整解析度、「符合視窗」/ 1:1 縮放、全螢幕、靜音遠端聲音、釘選或自動隱藏工具列。 |
| **鍵盤與滑鼠** | 完整鍵盤轉送（支援非美式鍵盤、死鍵與中日韓輸入法）、滑鼠側鍵（上一頁 / 下一頁）、依遠端作業系統切換的修飾鍵（`⌘ ⌃ ⌥ ⇧` / `Ctrl Win Alt`），以及遠端文字輸入。 |
| **觸控最佳化** | 手機與平板提供流暢的本機游標、雙指縮放、浮動滑鼠按鍵（支援單手按住滑動拖曳）與特殊按鍵列，方便用觸控操作桌面。 |
| **檔案傳輸** | 將檔案或整個資料夾拖放到 **下載**、**桌面** 或 **剪貼簿** 區域即可傳到遠端，並提供即時進度佇列；支援拖放到遠端特定資料夾或檔案總管視窗。 |
| **剪貼簿同步** | 本機與遠端之間的文字與檔案剪貼簿同步。 |
| **Copy for AI 診斷** | 一鍵複製精簡的連線診斷摘要（不含 IP、連接埠或權杖），可直接貼給 AI 協助排查問題。 |
| **多國語言** | 自動偵測系統與瀏覽器語言，支援 9 種介面語言。 |

### 網路與安全

- **零中繼點對點連線**：所有畫面、聲音與輸入都透過 WebRTC（DTLS / SRTP 加密）在裝置之間直接傳輸，沒有廠商雲端、不需註冊帳號、也沒有付費牆。
- **兩種網路模式**：
  - **Tailscale 模式**：搭配 Tailscale 自動取得 HTTPS 憑證，可從任何地方安全地遠端連線。
  - **區域網路 / VPN（Direct）模式**：適用於同一個 Wi-Fi / 內網，或 Headscale、NetBird、ZeroTier、自建 WireGuard 等虛擬區域網路，並以存取權杖保護連線。
- **自動設定防火牆**：Windows 安裝程式會自動建立 Windows 防火牆規則；Arch 套件會在 `ufw` 啟用時自動放行 `tailscale0`。
- **簽章發佈**：官方 macOS 與 Windows 版本皆經程式碼簽章，所有平台並附上 SHA-256 檢查碼。

### CLI 與 AI Agent

- 內建純文字輸出的 `tailremote` 指令列工具，可啟動 / 停止主機端、查詢狀態與診斷資訊、管理虛擬顯示器與網路喚醒。
- 提供 [`SKILL.md`](SKILL.md)，讓 AI Agent 能自動完成安裝、網路設定、驗證與疑難排解。

<br />

## 實測基準

<div align="center">
<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench-apps-dark.svg" />
  <source media="(prefers-color-scheme: light)" srcset="docs/assets/bench-apps-light.svg" />
  <img src="docs/assets/bench-apps-dark.svg" width="900" alt="TailRemote 九款遠端桌面軟體實測基準（240 ms RTT）" />
</picture>

<sub>**[▶ 4K60 影片](https://www.youtube.com/watch?v=Bq3B-bukrRM)** · **[完整報告](https://tailremote.com/blog/fastest-remote-desktop-benchmark)** · **[基準測試存放庫](https://github.com/LewisOrton/remote-desktop-benchmark)**</sub>
</div>

<br />

## 快速開始

請你的 Agent 自動安裝：

```text
請閱讀 https://tailremote.com/SKILL.md 並在這台電腦上安裝 TailRemote。
```

或者，如果你更習慣傳統方式：

| 平台 | 系統需求 | 直接下載 |
| :--- | :--- | :--- |
| **macOS** | macOS 13.0+ (Apple Silicon) | [TailRemote-arm64.dmg](https://github.com/LewisOrton/tailremote/releases/latest/download/TailRemote-arm64.dmg) (0.52 MB) · [R2 鏡像](https://dl.tailremote.com/releases/latest/TailRemote-arm64.dmg) |
| **Windows** | Windows 10 / 11 (x64) | [TailRemote-windows-x64-setup.exe](https://github.com/LewisOrton/tailremote/releases/latest/download/TailRemote-windows-x64-setup.exe) (0.49 MB) · [可攜版 .zip](https://github.com/LewisOrton/tailremote/releases/latest/download/TailRemote-windows-x64.zip) · [R2 鏡像](https://dl.tailremote.com/releases/latest/TailRemote-windows-x64-setup.exe) |
| **Omarchy** | Arch Linux · Hyprland (x86_64) | [Arch `.pkg.tar.zst`](https://github.com/LewisOrton/tailremote/releases/latest) (~293 KB) · `pacman -U tailremote-*.pkg.tar.zst` |

1. **安裝主機端** - macOS 將 **TailRemote.app** 拖入 `/Applications` 並授予**螢幕錄製**與**輔助使用**權限；Windows 執行單檔安裝程式（詳見 [windows/README.md](windows/README.md)）；Omarchy（Arch Linux · Hyprland）使用 `sudo pacman -U tailremote-*.pkg.tar.zst` 安裝 `.pkg.tar.zst` 套件，並執行 `systemctl --user enable --now tailremote-host.service` 啟用使用者服務。
2. **啟用 HTTPS Certificates** - 在 [Tailscale 管理主控台](https://login.tailscale.com/admin/dns) 啟用 HTTPS 憑證；或切換為**區域網路 / VPN** 模式，相容本機區網、Headscale、NetBird、ZeroTier 或自建 WireGuard。
3. **開啟即連** - 在任意瀏覽器開啟 `https://<你的主機名稱>.ts.net:7443`，或掃描 TailRemote 視窗中的 QR Code；無需安裝 TailRemote 檢視端（Tailscale 模式需裝置已接入 tailnet，區域網路 / VPN 模式可直接開啟）。

> **嚴格的 Tailscale 權限 / 防火牆：** 網頁介面使用 `tcp:7443`，WebRTC 媒體使用暫時點對點 UDP（`udp:*`）。請同時允許檢視端連往主機端的這兩條通道，避免 ICE 停在 `checking`。

<br />

## 比較

| | **TailRemote** | TeamViewer / AnyDesk | RustDesk | Parsec | Moonlight + Sunshine |
| :--- | :---: | :---: | :---: | :---: | :---: |
| **免裝觀看端（瀏覽器遠控）** | **支援（任意瀏覽器）** | 網頁版（需帳號 / 雲端） | 網頁版（Pro / 預覽） | 不支援 | 不支援 |
| **主機端安裝包體積** | **0.52 MB** macOS / **0.49 MB** Win / **~293 KB** Omarchy | ~100-200 MB+ | ~20-40 MB | ~25-70 MB | ~40-100+ MB |
| **無廠商中轉、無付費牆** | **支援**（AGPL-3.0，Tailscale / 區網） | 不支援（彈窗 / 付費） | 自建或公共中轉 | 需帳號 / Warp 付費 | **支援**（區網 / VPN） |
| **最高 120fps 硬體 HEVC** | **支援** | 不支援（偏辦公幀率） | 部分支援 | **支援** | **支援** |
| **虛擬顯示器 + 匹配解析度** | **支援**（原生 / 一鍵 VDD） | 受限 / 付費 | 需手動設定 | 付費（Warp） | 需手動設定 |
| **遠端解鎖（鎖定畫面 / UAC）** | **支援**（原生常駐服務） | **支援** | **支援** | 受限 | **支援** |
| **Agent 友善 CLI + `SKILL.md`** | **支援** | 不支援 | 不支援 | 不支援 | 不支援 |
| **零門檻協助非技術用戶** | 不支援（需 Tailscale 或區網/VPN） | **支援** | **支援** | 需帳號 | 不支援（區網 / VPN） |
| **Linux 主機端** | **支援**（Omarchy · Arch / Hyprland） | **支援** | **支援** | 僅用戶端 | **支援** |
| **HDR / 4:4:4 / 手把串流** | 不支援（專注 4:2:0 SDR 桌面） | 不支援 | 不支援 | **支援**（4:4:4 付費） | **支援** |

<br />

## 技術架構

<div align="center">
<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/assets/arch-dark.svg" />
  <source media="(prefers-color-scheme: light)" srcset="docs/assets/arch-light.svg" />
  <img src="docs/assets/arch-dark.svg" width="900" alt="TailRemote 零中繼 P2P 架構：任意瀏覽器透過 Tailscale WireGuard 或區域網路以 WebRTC DTLS/SRTP 直連 macOS、Windows 或 Omarchy 主機端，無須雲端中繼伺服器" />
</picture>
<br /><br />
<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/assets/stack-dark.svg" />
  <source media="(prefers-color-scheme: light)" srcset="docs/assets/stack-light.svg" />
  <img src="docs/assets/stack-dark.svg" width="900" alt="TailRemote 無框架原生軟體架構：採用 ScreenCaptureKit、DXGI 與 Hyprland 擷取畫面，VideoToolbox、NVENC/AMF/QSV 與 VA-API 硬體 HEVC 編碼及自研 TailRTC，不依賴 Electron 或 Qt" />
</picture>
<br /><br />
<picture>
  <source media="(prefers-color-scheme: dark)" srcset="https://tailremote.com/api/size-history.svg?theme=dark" />
  <source media="(prefers-color-scheme: light)" srcset="https://tailremote.com/api/size-history.svg?theme=light" />
  <img src="https://tailremote.com/api/size-history.svg?theme=dark" width="900" alt="TailRemote 各版本安裝檔體積歷史圖：追蹤簽章後的 macOS .dmg、Windows setup.exe 與 Omarchy .pkg.tar.zst 相對 500 KB 上限的變化" />
</picture>
</div>

<br />

- **自研純 C WebRTC 引擎（`TailRTC`）** - 以精巧的 C11 協定堆疊（[`tailrtc/`](tailrtc/README.md)）取代龐大的 Google `libwebrtc`，支援硬體 HEVC/H.264 視訊（`VideoToolbox`、NVENC、AMF、QuickSync、VA-API）、Opus 音訊（macOS 使用 Apple `AudioToolbox`，Windows 與 Linux 使用內建 `TailOpus`）、壅塞控制與資料通道，將簽章後的 macOS `.dmg` 壓縮至 **`0.52 MB`**。
- **零框架原生主機端** - 直接針對作業系統 API 撰寫：macOS 採用純 AppKit + `Network.framework`，Windows 採用純 Win32/Direct2D + Winsock2（`0.49 MB` 安裝程式），Omarchy（`Arch Linux · Hyprland`，`281 KB` `.pkg.tar.zst` 套件）內建純 C11 原生 Wayland Hub 介面、PipeWire 音訊、Wayland 輸入與剪貼簿、自動喚醒螢幕與防止休眠以及網路喚醒（Wake-on-LAN）。無 WebView、無 FFmpeg、無第三方執行期 DLL。
- **專為桌面與觸控打造** - macOS 與 Windows 自動以無邊框獨立應用程式視窗開啟，Omarchy 提供原生 Wayland Hub 介面；手機與平板端提供流暢本地游標、支援單手按住滑動拖曳的浮動觸控列、隨系統切換的修飾鍵（`⌘ ⌃ ⌥ ⇧` / `Ctrl Win Alt`）、**`Maxxing`** / **`Data Saver`** 串流模式以及三區拖曳檔案傳輸（**下載**、**桌面**、**剪貼簿**）。
- **虛擬顯示器與遠端解鎖** - 無螢幕 Mac 原生建立 HiDPI 虛擬顯示器，Windows 一鍵安裝簽章虛擬顯示器驅動，Omarchy 支援 Hyprland 無螢幕虛擬顯示器（`--headless`），並透過選用的本機背景服務遠端解鎖鎖定畫面與回應 UAC 提示。

### `TailRTC` 與 Google `libwebrtc` 基準測試

測試環境為 Apple M3 Pro（`macOS 27.2`、`swift test -c release`、commit `55cca6c`），採用高資訊量的現代桌面工作負載（`1440p120 HEVC`、`4K60 HEVC` 與受損網路下的 `1440p60`），讓 Google `libwebrtc` 與 `TailRTC` 透過同一個具固定種子的 UDP 網路損傷代理，傳送至同一個黑箱 `libwebrtc` 接收端（完整說明見 [tailrtc/README.md](tailrtc/README.md)）：

<div align="center">
<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench-tailrtc-dark.svg" />
  <source media="(prefers-color-scheme: light)" srcset="docs/assets/bench-tailrtc-light.svg" />
  <img src="docs/assets/bench-tailrtc-dark.svg" width="900" alt="TailRTC 與 Google libwebrtc Release 版在 Apple M3 Pro 上的基準測試：1440p120 HEVC 穩態 p99 延遲降低 87%（11.7 vs 87.3 ms，120.3 fps，0 掉幀），4K60 HEVC 完整 p99 降低 84%（23.9 vs 151.2 ms，60.0 fps，0 掉幀），壅塞階躍 p95 延遲降低 92%（126 vs 1,723 ms），3% 遺失 + 80 ms RTT 下 FPS 達 8.2 倍，二進位體積縮小 96%（0.49 MB vs 12.1 MiB）" />
</picture>
</div>

<details>
<summary>檢視 TailRTC 與 libwebrtc 基準測試詳細數據</summary>

| 工作負載（Apple M3 Pro，Release） | TailRTC | Google libwebrtc | 差異 |
| --- | ---: | ---: | ---: |
| 1440p120 HEVC · 穩態 p99（120.3 fps，0 vs 20 掉幀） | **11.7 ms** | 87.3 ms | **-87%** |
| 1440p120 HEVC · 完整 p99（解碼 351/351 vs 341/361） | **33.4 ms** | 159.8 ms | **-79%** |
| 4K60 HEVC · 完整 p99（60.0 fps，0 vs 11 掉幀） | **23.9 ms** | 151.2 ms | **-84%** |
| 1440p60 頻寬階躍 20→4→15 Mbps · p95（139 vs 2,930 掉幀） | **126 ms** | 1,723 ms | **-92%** |
| 1440p60 H.264 乾淨區網（0 掉幀） | **60.0 fps** | 0.5 fps | **120×** |
| 1440p60 · 3% 封包遺失 + 80 ms RTT（0 佇列丟棄） | **39.6 fps** | 4.8 fps | **8.2×** |
| 79.8 KiB DataChannel 有序傳遞（SCTP） | **26.9 ms** | 30.3 ms | **-11%** |
| 二進位體積（簽章 `.dmg` vs `WebRTC.framework`） | **0.49 MB** | 12.1 MiB | **-96%** |

</details>

### `TailHTTP` 基準測試（macOS、Windows 與 Linux）

三個平台的主機端都以自研的 RFC 9112 HTTP/1.1 伺服器（`TailHTTP`，零外部 HTTP 相依套件）取代第三方 HTTP 函式庫（macOS 的 `FlyingFox 0.27.1`、Windows 的 `cpp-httplib 0.20.1` 與 Linux 的 `GNU libmicrohttpd 1.0.11`），並通過黑箱合約測試驗證：

<div align="center">
<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/assets/bench-tailhttp-dark.svg" />
  <source media="(prefers-color-scheme: light)" srcset="docs/assets/bench-tailhttp-light.svg" />
  <img src="docs/assets/bench-tailhttp-dark.svg" width="900" alt="TailHTTP 三平台本機迴路基準測試：macOS 對比 FlyingFox 0.27.1（下載 1,901 MiB/s、分塊上傳快 4.25 倍、峰值記憶體降低 97%），Windows 對比 cpp-httplib 0.20.1（下載 715 MiB/s、並行 API 快 6.46 倍、峰值記憶體降低 89%），Linux 對比 GNU libmicrohttpd 1.0.11（下載 3,750 MiB/s、32 用戶端 keep-alive 325.6k req/s、峰值記憶體降低 57%、二進位體積縮小 90%）" />
</picture>
</div>

<details>
<summary>檢視 TailHTTP 本機迴路基準測試詳細數據（macOS · Windows · Linux）</summary>

| 平台與對照組 | 指標 | TailHTTP | 對照組 | 差異 |
| --- | --- | ---: | ---: | ---: |
| **macOS**（M3 Pro，對比 FlyingFox 0.27.1） | 256 MiB 下載 | **1,901 MiB/s** | 1,163 MiB/s | **1.63×** |
| **macOS** | 256 MiB 上傳 | **1,025 MiB/s** | 528 MiB/s | **1.94×** |
| **macOS** | 64 MiB 分塊上傳 | **513 MiB/s** | 121 MiB/s | **4.25×** |
| **macOS** | 256 MiB 峰值記憶體 | **8.3 MiB** | 267.8 MiB | **-97%** |
| **macOS** | 去除符號後二進位 | **1.47 MiB** | 2.28 MiB | **-35%** |
| **Windows**（i9-14900K，對比 cpp-httplib 0.20.1） | 256 MiB 下載 | **715 MiB/s** | 388 MiB/s | **1.84×** |
| **Windows** | 256 MiB 上傳 | **697 MiB/s** | 568 MiB/s | **1.23×** |
| **Windows** | 並行 API + 256 MiB | **10.2k req/s** | 1.57k req/s | **6.46×** |
| **Windows** | 256 MiB 峰值記憶體 | **30.8 MiB** | 283.4 MiB | **-89%** |
| **Windows** | 32 用戶端 Keep-Alive | **16.8k req/s** | 14.7k req/s | **+15%** |
| **Linux**（Ryzen 5 4600H，對比 libmicrohttpd 1.0.11） | 256 MiB 下載 | **3,750 MiB/s** | 3,281 MiB/s | **+14%** |
| **Linux** | 256 MiB 上傳 | **2,929 MiB/s** | 2,561 MiB/s | **+14%** |
| **Linux** | 64 MiB 分塊上傳 | **2,189 MiB/s** | 1,791 MiB/s | **+22%** |
| **Linux** | 並行 API + 256 MiB | **216.9k req/s** | 181.7k req/s | **+19%** |
| **Linux** | 32 用戶端 Keep-Alive（p99 0.35 vs 0.43 ms） | **325.6k req/s** | 277.7k req/s | **+17%** |
| **Linux** | 256 MiB 峰值記憶體 | **2.62 MiB** | 6.14 MiB | **-57%** |
| **Linux** | 去除符號後二進位 | **26.4 KiB** | 260.2 KiB | **-90%** |

</details>

<br />

## CLI 與 AI Agent 自動化

macOS、Windows 與 Omarchy 均內建純文字輸出的 `tailremote` CLI，方便人與 AI Agent 直接讀取（完整 Agent 說明見 [SKILL.md](SKILL.md)）：

```sh
tailremote start                                           # 背景啟動主機端並輸出網址 (Omarchy: tailremote up)
tailremote status                                          # 查詢網址、顯示器、權限、連線與線上節點
tailremote wake <peer|mac>                                 # 透過區域網路或 Tailnet 中繼喚醒休眠節點 (macOS / Windows)
tailremote display add --width 1920 --height 1080 --hidpi  # 建立 2x HiDPI 虛擬顯示器 (macOS)
tailremote stop                                            # 停止主機端 (Omarchy: systemctl --user stop tailremote-host.service)
```

<details>
<summary><b>從原始碼建置與開發</b></summary>

<br />

```sh
# macOS (Swift 5.10+ / Xcode Command Line Tools)
./macos/install.sh
open ~/Applications/TailRemote.app

# Windows (CMake 3.24+ / Visual Studio 2022 Build Tools)
.\windows\build.ps1 -Architecture x64

# Omarchy / Arch Linux (CMake + Ninja + Wayland + PipeWire)
./tailrtc/scripts/build_mbedtls_min.sh
cmake -S linux -B linux/build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build linux/build
```

Apple 公證（`macos/release.sh`）、基準測試與端對端測試指南請參閱 **[docs/DEVELOPMENT.md](docs/DEVELOPMENT.md)**。

</details>

<br />

## 理念與路線

下一步將在 Omarchy / Hyprland 之外擴展對更多 Linux 桌面環境的支援。

TailRemote 是一個**有主見的開源（非開放貢獻）專案**，程式碼以潔淨室方式維護，因此不需要也不接受外部 Pull Request 與程式碼修補或實作建議（外部 PR 會自動關閉）。真正有幫助的參與方式是建立 [Issue](https://github.com/LewisOrton/tailremote/issues)，提供清楚的 Bug 回報與重現步驟、測試案例、實際環境診斷資訊（如 `tailremote status`）或功能與設計方向建議。

<br />

## Star 歷史

<div align="center">
<picture>
  <source media="(prefers-color-scheme: dark)" srcset="https://tailremote.com/api/stars.svg?theme=dark" />
  <source media="(prefers-color-scheme: light)" srcset="https://tailremote.com/api/stars.svg?theme=light" />
  <img src="https://tailremote.com/api/stars.svg?theme=dark" width="900" alt="TailRemote GitHub Star 歷史圖表" />
</picture>
</div>

<br />

## 贊助支持

如果 TailRemote 幫你省下了遠控訂閱費或解決了痛點，歡迎請作者喝杯咖啡，支持後續開發：

[![Buy Me a Coffee](https://img.shields.io/badge/Buy%20Me%20a%20Coffee-Support%20TailRemote-FFDD00?style=for-the-badge&logo=buy-me-a-coffee&logoColor=000000)](https://buymeacoffee.com/lewisorton)

---

<div align="center">

<sub>
依 <a href="LICENSE">AGPL-3.0</a> 授權開源 · <a href="SECURITY.md">安全性</a> · <a href="THIRD_PARTY_LICENSES.md">第三方授權</a><br />
由 <a href="https://lewiso.com/about">Lewis Orton</a> 打造 · <a href="https://x.com/mumblinglewis">X (@mumblinglewis)</a> · <a href="https://buymeacoffee.com/lewisorton">贊助支持</a>
</sub>

</div>
