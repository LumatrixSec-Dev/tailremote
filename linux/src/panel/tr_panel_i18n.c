#include "tr_panel_i18n.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

typedef struct {
    const char *en;
    const char *zh_hant;
    const char *zh_hans;
} tr_i18n_entry_t;

/* Printf conversions in each translation must match the English key exactly
 * (checked by tests/test_panel_i18n.c). */
static const tr_i18n_entry_t k_entries[] = {
    /* Header status pill */
    { "Ready", "就緒", "就绪" },
    { "Offline", "離線", "离线" },
    { "No Display", "無顯示器", "无显示器" },
    { "%d connected", "%d 個已連線", "%d 个已连接" },

    /* Share tabs and Tailscale card */
    { "LAN / VPN", "區網 / VPN", "局域网 / VPN" },
    { "Share This Device", "分享此裝置", "分享此设备" },
    { "Scan QR or copy link to connect", "用手機掃碼，或複製連結", "用手机扫码，或复制链接" },
    { "Tailscale isn't connected", "Tailscale 未連線", "Tailscale 未连接" },
    { "Tailscale needs sign-in", "Tailscale 需要登入", "Tailscale 需要登录" },
    { "Tailscale isn't installed", "尚未安裝 Tailscale", "尚未安装 Tailscale" },
    { "Tailscale isn't running", "Tailscale 未執行", "Tailscale 未运行" },
    { "Tailscale needs attention", "Tailscale 需要處理", "Tailscale 需要处理" },
    { "Copied", "已複製", "已复制" },
    { "Copy Link", "複製連結", "复制链接" },
    { "Fix with AI", "用 AI 排錯", "用 AI 排错" },
    { "Copy Prompt for AI", "複製給 AI 排錯", "复制给 AI 排错" },

    /* Direct Network card */
    { "Direct Network", "直連網路", "直连网络" },
    { "Direct Network needs attention", "直連網路需要處理", "直连网络需要处理" },
    { "Accessible on your local network or VPN", "可從區域網路或 VPN 連線", "可从局域网或 VPN 连接" },
    { "Share over LAN or VPN without Tailscale", "不需 Tailscale，透過區網或 VPN 分享", "无需 Tailscale，通过局域网或 VPN 分享" },
    { "No local network interface found", "找不到區域網路介面", "找不到局域网接口" },

    /* My Devices */
    { "My Devices", "我的裝置", "我的设备" },
    { "Scanning devices...", "正在搜尋裝置…", "正在搜索设备…" },
    { "No TailRemote devices found", "找不到其他 TailRemote 裝置", "找不到其他 TailRemote 设备" },
    { "Controlling this PC", "正在控制此電腦", "正在控制此电脑" },
    { "Online", "線上", "在线" },
    { "Offline · just now", "離線 · 剛剛", "离线 · 刚刚" },
    { "Offline · %lldm ago", "離線 · %lld 分鐘前", "离线 · %lld 分钟前" },
    { "Offline · %lldh ago", "離線 · %lld 小時前", "离线 · %lld 小时前" },
    { "Offline · %lldd ago", "離線 · %lld 天前", "离线 · %lld 天前" },
    { "Connecting...", "連線中…", "连接中…" },
    { "Show", "顯示", "显示" },
    { "Connect", "連線", "连接" },
    { "Waking...", "喚醒中…", "唤醒中…" },
    { "Wake", "喚醒", "唤醒" },
    { "Wake sent via %s", "已透過 %s 傳送喚醒封包", "已通过 %s 发送唤醒包" },
    { "Wake signal sent", "已傳送喚醒封包", "已发送唤醒包" },
    { "Wake failed", "喚醒失敗", "唤醒失败" },
    { "Failed to start Wake-on-LAN worker", "無法啟動網路喚醒程序", "无法启动网络唤醒程序" },
    { "Devices refreshed", "已重新整理裝置", "已刷新设备" },

    /* Footer */
    { "Launch at Login", "登入時啟動", "登录时启动" },
    { "TailRemote v%s — Up to date", "TailRemote v%s — 已是最新版本", "TailRemote v%s — 已是最新版本" },

    /* Toasts */
    { "Opened %s to troubleshoot", "已開啟 %s 協助排錯", "已打开 %s 协助排错" },
    { "Copied prompt for AI", "已複製 · 貼給 AI", "已复制 · 粘贴给 AI" },
    { "Clipboard copy failed", "複製到剪貼簿失敗", "复制到剪贴板失败" },
    { "Install wl-clipboard to copy", "請安裝 wl-clipboard 才能複製", "请安装 wl-clipboard 才能复制" },
    { "No Share URL available", "目前沒有可分享的連結", "目前没有可分享的链接" },
    { "No Direct Network URL available", "目前沒有直連網路連結", "目前没有直连网络链接" },
    { "Start TailRemote host to enable Direct Network", "請先啟動 TailRemote 主機端再啟用直連網路", "请先启动 TailRemote 主机端再启用直连网络" },
    { "Failed to update Direct Network listener", "無法更新直連網路監聽", "无法更新直连网络监听" },
    { "Port must be 1024-65535 (not 7443/17581)", "連接埠須為 1024-65535（不可為 7443/17581）", "端口须为 1024-65535（不可为 7443/17581）" },
    { "TailRemote host is not running", "TailRemote 主機端未執行", "TailRemote 主机端未运行" },
    { "Failed to update Direct Network port", "無法更新直連網路連接埠", "无法更新直连网络端口" },
    { "Direct Network port updated", "已更新直連網路連接埠", "已更新直连网络端口" },
    { "Failed to rotate Direct Network token", "無法重設直連網路存取權杖", "无法重置直连网络访问令牌" },
    { "Direct Network token rotated", "已重設存取權杖", "已重置访问令牌" },
    { "Could not update autostart entry", "無法更新開機自動啟動設定", "无法更新开机自动启动设置" },
    { "Out of memory", "記憶體不足", "内存不足" },

    /* "Fix with AI" prompt */
    { "Help me troubleshoot TailRemote on %s (host: %s). "
      "Status: Tailscale=%s; tailremote host=%s%s%s. "
      "Please help get Tailscale (tailscale up / serve), hardware video encoding "
      "(NVENC / VA-API), and Hyprland screen capture working cleanly.",
      "請協助我排查 %s 上的 TailRemote 問題（主機：%s）。"
      "狀態：Tailscale=%s；tailremote 主機端=%s%s%s。"
      "請協助讓 Tailscale（tailscale up / serve）、硬體影像編碼"
      "（NVENC / VA-API）與 Hyprland 螢幕擷取正常運作。",
      "请协助我排查 %s 上的 TailRemote 问题（主机：%s）。"
      "状态：Tailscale=%s；tailremote 主机端=%s%s%s。"
      "请协助让 Tailscale（tailscale up / serve）、硬件视频编码"
      "（NVENC / VA-API）与 Hyprland 屏幕捕获正常工作。" },
    { "not connected", "未連線", "未连接" },
    { "reachable", "可連線", "可连接" },
    { "not reachable", "無法連線", "无法连接" },
};

static tr_panel_lang_t g_lang = TR_LANG_EN;

static bool str_has_ci(const char *haystack, const char *needle) {
    size_t n = strlen(needle);
    for (const char *p = haystack; *p; ++p) {
        if (strncasecmp(p, needle, n) == 0) return true;
    }
    return false;
}

bool tr_panel_lang_from_tag(const char *tag, tr_panel_lang_t *out) {
    if (!tag) return false;
    while (*tag && isspace((unsigned char)*tag)) ++tag;
    if (!*tag || strcmp(tag, "C") == 0 || strncmp(tag, "C.", 2) == 0 || strcmp(tag, "POSIX") == 0) {
        return false;
    }
    if (strncasecmp(tag, "zh", 2) == 0 && (tag[2] == '\0' || tag[2] == '_' || tag[2] == '-' || tag[2] == '.')) {
        bool hant = str_has_ci(tag, "hant") || str_has_ci(tag, "_tw") || str_has_ci(tag, "-tw") ||
                    str_has_ci(tag, "_hk") || str_has_ci(tag, "-hk") ||
                    str_has_ci(tag, "_mo") || str_has_ci(tag, "-mo");
        if (out) *out = hant ? TR_LANG_ZH_HANT : TR_LANG_ZH_HANS;
        return true;
    }
    if (strncasecmp(tag, "en", 2) == 0 && (tag[2] == '\0' || tag[2] == '_' || tag[2] == '-' || tag[2] == '.')) {
        if (out) *out = TR_LANG_EN;
        return true;
    }
    return false;
}

/* The first variable that is set (and not C/POSIX) decides. LANGUAGE is a
 * colon-separated preference list; its first supported entry wins. */
static tr_panel_lang_t detect_from_env(void) {
    static const char *const vars[] = { "TAILREMOTE_LANG", "LANGUAGE", "LC_ALL", "LC_MESSAGES", "LANG" };
    for (size_t i = 0; i < sizeof(vars) / sizeof(vars[0]); ++i) {
        const char *v = getenv(vars[i]);
        if (!v || !v[0] || strcmp(v, "C") == 0 || strncmp(v, "C.", 2) == 0 || strcmp(v, "POSIX") == 0) {
            continue;
        }
        char buf[256];
        size_t len = strlen(v);
        if (len >= sizeof(buf)) len = sizeof(buf) - 1;
        memcpy(buf, v, len);
        buf[len] = '\0';
        char *save = NULL;
        for (char *tok = strtok_r(buf, ":", &save); tok; tok = strtok_r(NULL, ":", &save)) {
            tr_panel_lang_t lang;
            if (tr_panel_lang_from_tag(tok, &lang)) return lang;
        }
        return TR_LANG_EN;
    }
    return TR_LANG_EN;
}

void tr_panel_i18n_init(bool can_render_cjk) {
    g_lang = can_render_cjk ? detect_from_env() : TR_LANG_EN;
}

void tr_panel_i18n_set(tr_panel_lang_t lang) {
    g_lang = lang;
}

tr_panel_lang_t tr_panel_i18n_current(void) {
    return g_lang;
}

const char *tr_panel_tr(const char *en) {
    if (!en || g_lang == TR_LANG_EN) return en;
    for (size_t i = 0; i < sizeof(k_entries) / sizeof(k_entries[0]); ++i) {
        if (strcmp(k_entries[i].en, en) == 0) {
            const char *s = (g_lang == TR_LANG_ZH_HANT) ? k_entries[i].zh_hant : k_entries[i].zh_hans;
            return (s && s[0]) ? s : en;
        }
    }
    return en;
}

void tr_panel_utf8_trim(char *s) {
    if (!s) return;
    size_t len = strlen(s);
    if (len == 0) return;
    /* Walk back over continuation bytes to the lead byte of the last sequence. */
    size_t i = len;
    size_t cont = 0;
    while (i > 0 && ((unsigned char)s[i - 1] & 0xC0) == 0x80 && cont < 3) {
        --i;
        ++cont;
    }
    if (i == 0) {
        s[0] = '\0';
        return;
    }
    unsigned char lead = (unsigned char)s[i - 1];
    size_t need = (lead & 0x80) == 0x00 ? 0
                : (lead & 0xE0) == 0xC0 ? 1
                : (lead & 0xF0) == 0xE0 ? 2
                : (lead & 0xF8) == 0xF0 ? 3
                                        : 0;
    if ((lead & 0x80) != 0 && cont < need) s[i - 1] = '\0';
}

/* Test hooks */
size_t tr_panel_i18n_entry_count(void) {
    return sizeof(k_entries) / sizeof(k_entries[0]);
}

void tr_panel_i18n_entry(size_t i, const char **en, const char **zh_hant, const char **zh_hans) {
    *en = k_entries[i].en;
    *zh_hant = k_entries[i].zh_hant;
    *zh_hans = k_entries[i].zh_hans;
}
