#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include "tr_panel_i18n.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

size_t tr_panel_i18n_entry_count(void);
void tr_panel_i18n_entry(size_t i, const char **en, const char **zh_hant, const char **zh_hans);

#define CHECK(cond)                                                               \
    do {                                                                          \
        if (!(cond)) {                                                            \
            fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);       \
            exit(1);                                                              \
        }                                                                         \
    } while (0)

/* Collect printf conversions ("%s", "%lld", ...) so translations can be
 * checked to take exactly the same arguments as the English key. */
static void conversions(const char *s, char *out, size_t cap) {
    size_t n = 0;
    out[0] = '\0';
    for (const char *p = s; *p; ++p) {
        if (*p != '%') continue;
        ++p;
        if (*p == '%') continue;
        while (*p && strchr("0123456789.-+ #lhzjt", *p)) {
            if (n + 1 < cap) out[n++] = *p;
            ++p;
        }
        if (*p && n + 2 < cap) {
            out[n++] = *p;
            out[n++] = '|';
        }
        if (!*p) break;
    }
    out[n] = '\0';
}

static bool valid_utf8(const char *s) {
    const unsigned char *p = (const unsigned char *)s;
    while (*p) {
        size_t need = (*p & 0x80) == 0 ? 0 : (*p & 0xE0) == 0xC0 ? 1 : (*p & 0xF0) == 0xE0 ? 2 : (*p & 0xF8) == 0xF0 ? 3 : 9;
        if (need == 9) return false;
        ++p;
        for (size_t i = 0; i < need; ++i, ++p) {
            if ((*p & 0xC0) != 0x80) return false;
        }
    }
    return true;
}

static void test_table(void) {
    size_t n = tr_panel_i18n_entry_count();
    CHECK(n > 40);
    for (size_t i = 0; i < n; ++i) {
        const char *en, *hant, *hans;
        tr_panel_i18n_entry(i, &en, &hant, &hans);
        CHECK(en && en[0] && hant && hant[0] && hans && hans[0]);
        CHECK(valid_utf8(hant) && valid_utf8(hans));
        char ce[64], ct[64], cs[64];
        conversions(en, ce, sizeof(ce));
        conversions(hant, ct, sizeof(ct));
        conversions(hans, cs, sizeof(cs));
        if (strcmp(ce, ct) != 0 || strcmp(ce, cs) != 0) {
            fprintf(stderr, "format mismatch for \"%s\": en=%s hant=%s hans=%s\n", en, ce, ct, cs);
            exit(1);
        }
        for (size_t j = i + 1; j < n; ++j) {
            const char *en2, *a, *b;
            tr_panel_i18n_entry(j, &en2, &a, &b);
            CHECK(strcmp(en, en2) != 0);
        }
    }
}

static void test_lookup(void) {
    tr_panel_i18n_set(TR_LANG_EN);
    CHECK(strcmp(TR_("Launch at Login"), "Launch at Login") == 0);
    tr_panel_i18n_set(TR_LANG_ZH_HANT);
    CHECK(strcmp(TR_("Launch at Login"), "登入時啟動") == 0);
    CHECK(strcmp(TR_("Not in the table"), "Not in the table") == 0);
    tr_panel_i18n_set(TR_LANG_ZH_HANS);
    CHECK(strcmp(TR_("Launch at Login"), "登录时启动") == 0);
    tr_panel_i18n_set(TR_LANG_EN);
}

static void test_tags(void) {
    tr_panel_lang_t l;
    CHECK(tr_panel_lang_from_tag("zh_TW.UTF-8", &l) && l == TR_LANG_ZH_HANT);
    CHECK(tr_panel_lang_from_tag("zh-Hant", &l) && l == TR_LANG_ZH_HANT);
    CHECK(tr_panel_lang_from_tag("zh_HK", &l) && l == TR_LANG_ZH_HANT);
    CHECK(tr_panel_lang_from_tag("zh_CN.UTF-8", &l) && l == TR_LANG_ZH_HANS);
    CHECK(tr_panel_lang_from_tag("zh", &l) && l == TR_LANG_ZH_HANS);
    CHECK(tr_panel_lang_from_tag("en_US.UTF-8", &l) && l == TR_LANG_EN);
    CHECK(!tr_panel_lang_from_tag("C.UTF-8", &l));
    CHECK(!tr_panel_lang_from_tag("POSIX", &l));
    CHECK(!tr_panel_lang_from_tag("ja_JP.UTF-8", &l));
    CHECK(!tr_panel_lang_from_tag("zu_ZA", &l));
}

static void clear_env(void) {
    unsetenv("TAILREMOTE_LANG");
    unsetenv("LANGUAGE");
    unsetenv("LC_ALL");
    unsetenv("LC_MESSAGES");
    unsetenv("LANG");
}

static void test_env(void) {
    clear_env();
    setenv("LANG", "zh_TW.UTF-8", 1);
    tr_panel_i18n_init(true);
    CHECK(tr_panel_i18n_current() == TR_LANG_ZH_HANT);

    /* Without Pango the Cairo toy font path cannot draw CJK: stay English. */
    tr_panel_i18n_init(false);
    CHECK(tr_panel_i18n_current() == TR_LANG_EN);

    /* Explicit override wins over the locale. */
    setenv("TAILREMOTE_LANG", "en", 1);
    tr_panel_i18n_init(true);
    CHECK(tr_panel_i18n_current() == TR_LANG_EN);
    unsetenv("TAILREMOTE_LANG");

    /* LANGUAGE preference list: first supported entry wins. */
    setenv("LANGUAGE", "ja:zh_CN:en", 1);
    tr_panel_i18n_init(true);
    CHECK(tr_panel_i18n_current() == TR_LANG_ZH_HANS);

    /* An unsupported language that is set decides (English), not a later variable. */
    clear_env();
    setenv("LC_ALL", "ja_JP.UTF-8", 1);
    setenv("LANG", "zh_TW.UTF-8", 1);
    tr_panel_i18n_init(true);
    CHECK(tr_panel_i18n_current() == TR_LANG_EN);

    /* C locale is skipped. */
    clear_env();
    setenv("LC_ALL", "C.UTF-8", 1);
    setenv("LANG", "zh_TW.UTF-8", 1);
    tr_panel_i18n_init(true);
    CHECK(tr_panel_i18n_current() == TR_LANG_ZH_HANT);
    clear_env();
}

static void test_utf8_trim(void) {
    char a[16] = "ab\xE5\x96";  /* "ab" + first two bytes of a 3-byte char */
    tr_panel_utf8_trim(a);
    CHECK(strcmp(a, "ab") == 0);
    char b[16] = "ab\xE5\x96\x9A"; /* complete char is kept */
    tr_panel_utf8_trim(b);
    CHECK(strcmp(b, "ab\xE5\x96\x9A") == 0);
    char c[16] = "abc";
    tr_panel_utf8_trim(c);
    CHECK(strcmp(c, "abc") == 0);
    char d[16] = "\xE5";
    tr_panel_utf8_trim(d);
    CHECK(d[0] == '\0');
}

int main(void) {
    test_table();
    test_lookup();
    test_tags();
    test_env();
    test_utf8_trim();
    printf("test_panel_i18n: OK\n");
    return 0;
}
